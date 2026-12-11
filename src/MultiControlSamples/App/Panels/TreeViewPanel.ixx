export module MultiControlSamples:App.TreeViewPanel;
import std;
import ModernWin32;
import :Panel;
import :Controls;
import :App.SamplePanel;

namespace MultiControlSamples::TreeViewStrings
{
	const auto SampleTitle = std::wstring{
LR"(Tree View (in progress))"
	};

	const auto AboutTextLabel = std::wstring{
LR"(Tree View (in progress))"
	};

	const auto TextDescription = std::wstring{
LR"(Tree Views display data.)"
	};
}

export namespace MultiControlSamples
{
	class TreeViewPanel : public SamplePanel
	{
	public:
		TreeViewPanel(Win32::HWND parent)
			: SamplePanel{
				parent,
				TreeViewStrings::SampleTitle,
				TreeViewStrings::TextDescription,
				TreeViewStrings::AboutTextLabel
			}
		{
			ApplyLayout();
		}

		[[nodiscard]]
		auto GetMainControl(this auto&& self) noexcept -> Win32::HWND
		{
			return nullptr;
		}

	private:
	};
}