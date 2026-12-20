export module MultiControlSamples:App.AllPanels;
import stdx;
import Win32;
import ModernWin32;
import :App.ProgressBarPanel;
import :App.IntroPanel;
import :App.PanelId;
import :App.TrackBarPanel;
import :App.RichEditPanel;
import :App.ListViewPanel;
import :App.TreeViewPanel;
import :App.EditPanel;

export namespace MultiControlSamples
{
	class AllPanels
	{
	public:
		AllPanels(Win32::HWND parent, auto&& onPanelSwitched)
			: m_parent{ parent }
			, m_onPanelSwitched{ std::move(onPanelSwitched) }
		{
			BackToIntroPanel();
		}

		// Deferred panel switch for cases where we are unable to change panels
		// due to running a callback lambda in the currently executing panel.
		void SwitchToPanelDeferred()
		{
			auto pending = std::exchange(m_pendingPanel, std::nullopt);
			if (not pending)
			{
				return;
			}
			
			if (*pending == PanelId::ProgressBarPanel)
			{
				SwitchToPanel<ProgressBarPanel>(m_parent);
			}
			else if (*pending == PanelId::TrackBarPanel)
			{
				SwitchToPanel<TrackBarPanel>(m_parent);
			}
			else if (*pending == PanelId::RichEditPanel)
			{
				SwitchToPanel<RichEditPanel>(m_parent);
			}
			else if (*pending == PanelId::TreeViewPanel)
			{
				SwitchToPanel<TreeViewPanel>(m_parent);
			}
			else if (*pending == PanelId::ListViewPanel)
			{
				SwitchToPanel<ListViewPanel>(m_parent);
			}
			else if (*pending == PanelId::EditPanel)
			{
				SwitchToPanel<EditPanel>(m_parent);
			}
			else
			{
				Win32::MessageBoxW(
					m_parent,
					L"This sample is not yet implemented! Check back later.",
					L"Sorry!",
					Win32::MessageBoxFlags::Ok | Win32::MessageBoxFlags::IconExclamation);
			}
		}

		template<typename TPanel>
		auto SwitchToPanel(this auto&& self, auto&&...args) -> decltype(self)
		{
			// To avoid flicker and rendering/responsiveness issues, we first create 
			// the new panel, hide the old one, show the new panel and then destroy 
			// the old panel. This ensures that the display is always showing something
			// and is not getting delayed by the destruction of the old panel.
			
			// Create the new panel
			auto newPanel = std::make_unique<TPanel>(std::forward<decltype(args)>(args)...);
			// Hide the current panel, if any
			self.m_currentPanel.Visit(
				[](std::monostate) {},
				[](auto&& panel) 
				{ 
					if (panel) 
						panel->Hide(); 
				}
			);
			// Show the new panel
			newPanel->Show();
			// Replace the old panel with the new one, which destroys the old panel
			self.m_currentPanel.Emplace<std::unique_ptr<TPanel>>(std::move(newPanel));
			self.m_onPanelSwitched();
			return self;
		}

		auto BackToIntroPanel() -> void
		{
			SwitchToPanel<IntroPanel>(
				m_parent,
				[this](PanelId sampleId)
				{
					// We cannot immediate switch panels from within this lambda,
					// as it would destroy IntroPanel while this lambda is still
					// executing.
					m_pendingPanel = sampleId;
				});
		}

		auto OnResized(this auto&& self, unsigned width, unsigned height) -> decltype(self)
		{
			self.ApplyLayout();
			return self;
		}

		auto OnDpiChanged(this auto&& self, Win32::RECT suggested, unsigned dpi) -> decltype(self)
		{
			self.ApplyLayout();
			return self;
		}

		auto ApplyLayout(this auto&& self) -> decltype(self)
		{
			self.m_currentPanel.Visit(
				[](std::monostate) {},
				[](auto&& panel) { panel->ApplyLayout(); }
			);
			return self;
		}

		auto IsInSamplePanel(this auto&& self) -> bool
		{
			return self.m_currentPanel.Visit(
				[](std::monostate) { return false; },
				[](const std::unique_ptr<IntroPanel>&) { return false; },
				[](const auto&) { return true; }
			);
		}

		// Pass in invocables that accept non-smart pointer references to the panels,
		// e.g. [](IntroPanel&) { ... }, [](ProgressBarPanel&) { ... }, etc.
		auto ForPanel(this auto&& self, auto&&...fns) -> auto
		{
			return self.m_currentPanel.Visit(
				[...fns = std::forward<decltype(fns)>(fns)](auto&& panel) mutable
				{
					if constexpr (std::same_as<std::remove_cvref_t<decltype(panel)>, std::monostate>)
					{
						// monostate is not a unique_ptr, so we need to pass it by value to the overload set.
						return stdx::Overload{ std::forward<decltype(fns)>(fns)..., }(std::monostate{});
					}
					else
					{
						// Otherwise, we have a unique_ptr that we can dereference and pass to the overload set.
						return stdx::Overload{ std::forward<decltype(fns)>(fns)... }(*panel.get());
					}
				}
			);
		}

	private:
		std::move_only_function<auto()->void> m_onPanelSwitched;

		std::optional<PanelId> m_pendingPanel;
		Win32::HWND m_parent = nullptr;
		stdx::Variant<
			std::monostate, 
			std::unique_ptr<IntroPanel>,
			std::unique_ptr<ProgressBarPanel>,
			std::unique_ptr<TrackBarPanel>,
			std::unique_ptr<RichEditPanel>,
			std::unique_ptr<ListViewPanel>,
			std::unique_ptr<TreeViewPanel>,
			std::unique_ptr<EditPanel>
		> m_currentPanel;
	};
}
