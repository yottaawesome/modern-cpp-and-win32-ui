export module MultiControlSamples:App.AllPanels;
import stdx;
import Win32;
import ModernWin32;
import :App.ProgressBarPanel;
import :App.IntroPanel;
import :App.PanelId;

export namespace MultiControlSamples
{
	class AllPanels
	{
	public:
		AllPanels(Win32::HWND parent, auto&& onPanelSwitched)
			: m_parent{ parent }
			, OnPanelSwitched{ std::move(onPanelSwitched) }
		{
			SwitchToPanel<IntroPanel>(
				m_parent, 
				[this](PanelId sampleId) 
				{
					m_pendingPanel = sampleId;
				});
		}

		std::move_only_function<auto()->void> OnPanelSwitched;

		auto ProcessPendingSwitch() -> bool
		{
			if (auto pending = std::exchange(m_pendingPanel, std::nullopt); pending)
			{
				switch (*pending)
				{
					case PanelId::ProgressBarPanel:
					{
						SwitchToPanel<ProgressBarPanel>(m_parent);
						return true;
					}

					default:
						throw Error::RuntimeError{ "Unknown panel ID requested for switch" };
				}
			}
			return false;
		}


		template<typename TPanel>
		auto SwitchToPanel(this auto&& self, auto&&...args) -> decltype(self)
		{
			auto newPanel = std::make_unique<TPanel>(std::forward<decltype(args)>(args)...);
			self.m_currentPanel.Visit(
				[](std::monostate) {},
				[](auto&& panel) 
				{ 
					if (panel) 
						panel->Hide(); 
				}
			);
			newPanel->Show();
			self.m_currentPanel.Emplace<std::unique_ptr<TPanel>>(std::move(newPanel));
			self.OnPanelSwitched();
			return self;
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

	private:
		std::optional<PanelId> m_pendingPanel;
		Win32::HWND m_parent = nullptr;
		stdx::Variant<
			std::monostate, 
			std::unique_ptr<IntroPanel>,
			std::unique_ptr<ProgressBarPanel>
		> m_currentPanel;
	};
}
