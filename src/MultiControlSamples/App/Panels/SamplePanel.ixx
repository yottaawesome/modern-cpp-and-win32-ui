export module MultiControlSamples:App.SamplePanel;
import std;
import ModernWin32;
import :Panel;
import :Controls;

export namespace MultiControlSamples
{
	class SamplePanel
	{
	public:
		SamplePanel(Win32::HWND parent, const std::wstring& title)
			: m_parent{ parent }
		{
			m_titleLabel.SetText(title);
		}

		auto Show(this auto&& self) -> decltype(self)
		{
			self.m_panel.Show();
			return self;
		}

		auto Hide(this auto&& self) -> decltype(self)
		{
			self.m_panel.Hide();
			return self;
		}

	protected:
		Win32::HWND m_parent = nullptr;
		PanelWindow m_panel =
			PanelWindow::CreateArgs{
				.X = 0,
				.Y = 0,
				.Width = 800,
				.Height = 500,
				.Parent = m_parent
		};

		StaticLabelControl m_titleLabel =
			StaticLabelControl::CreateArgs{
				.TitleOrText = L"Rich Edit (in progress)",
				.X = 0,
				.Y = 0,
				.Width = 300,
				.Height = 15,
				.Parent = m_panel.GetHwnd()
		};

		LinkLabelControl m_descriptionLabel =
			LinkLabelControl::CreateArgs{
				.TitleOrText = std::wstring{ L"This is in progress" },
				.X = 25,
				.Y = 25,
				.Width = 300,
				.Height = 25,
				.Parent = m_panel.GetHwnd()
		};
		GroupBoxControl m_groupBox =
			GroupBoxControl::CreateArgs{
				.TitleOrText = L"About progress bars",
				.X = Dpi::ToPixels(10, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(10, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(300, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(100, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd()
		};
	};
}
