module;

#include <windows.h>
#include <commctrl.h>
#include <uxtheme.h>
#include <Richedit.h>

export module Win32;
import std;

export namespace Win32
{
	template<auto VValue>
	struct Constant
	{
		using TValue = decltype(
			[] 
			{
				if constexpr (std::invocable<decltype(VValue)>)
					return VValue();
				else
					return VValue;
			}());

		constexpr static auto operator()() noexcept -> TValue
		{
			if constexpr (std::invocable<decltype(VValue)>)
				return VValue();
			else
				return VValue;
		}

		operator TValue() const noexcept
		{
			return operator()();
		}
	};

	using
		::HANDLE,
		::DWORD,
		::PDWORD,
		::HINSTANCE,
		::HMODULE,
		::LPWSTR,
		::WCHAR,
		::WTSSESSION_NOTIFICATION,
		::LPVOID,
		::MSG,
		::NMHDR,
		::UINT,
		::HWND,
		::WPARAM,
		::LPARAM,
		::USHORT,
		::HBRUSH,
		::STARTUPINFO,
		::LRESULT,
		::WNDCLASSEXW,
		::CREATESTRUCTW,
		::LONG_PTR,
		::HICON,
		::HBITMAP,
		::HDC,
		::LPSTR,
		::HMENU,
		::PAINTSTRUCT,
		::PBRANGE,
		::DWORD_PTR,
		::ULONG_PTR,
		::UINT_PTR,
		::RECT,
		::HFONT,
		::NONCLIENTMETRICS,
		::BOOL,
		::CREATESTRUCT,
		::NONCLIENTMETRICSW,
		::POINT,
		::MENUINFO,
		::MENUITEMINFOW,
		::NMLINK,
		::COLORREF,
		::LVCOLUMNW,
		::LVITEMW,
		::IsWindowVisible,
		::LoadLibraryW,
		::GetProcAddress,
		::GetWindowTextW,
		::GetWindowTextLengthW,
		::TrackPopupMenu,
		::MessageBoxW,
		::MessageBoxExW,
		::ShellExecuteW,
		::ShellExecuteExW,
		::SetMenuItemInfoW,
		::SetMenuInfo,
		::DestroyMenu,
		::CreateMenu,
		::CreatePopupMenu,
		::AppendMenuW,
		::SetMenu,
		::GetMenu,
		::DrawThemeParentBackground,
		::InvalidateRect,
		::SetWindowTextW,
		::GetStockObject,
		::GetWindowRect,
		::MapWindowPoints,
		::SetLastError,
		::MulDiv,
		::GetDpiForWindow,
		::SystemParametersInfoForDpi,
		::GetAncestor,
		::ShowWindow,
		::SetWindowPos,
		::GetParent,
		::SetParent,
		::EnumChildWindows,
		::SystemParametersInfoW,
		::CreateFontW,
		::CreateFontIndirectW,
		::DeleteObject,
		::GetClientRect,
		::DefSubclassProc,
		::SetWindowSubclass,
		::RemoveWindowSubclass,
		::InitCommonControls,
		::OutputDebugStringA,
		::OutputDebugStringW,
		::SendMessageW,
		::BeginPaint,
		::EndPaint,
		::DestroyWindow,
		::CreateWindowExW,
		::FormatMessageA,
		::GetLastError,
		::LocalFree,
		::RegisterClassExW,
		::GetWindowLongPtrW,
		::SetWindowLongPtrW,
		::DefWindowProcW,
		::PostQuitMessage,
		::LoadCursorW,
		::GetMessageW,
		::TranslateMessage,
		::GetModuleHandleW,
		::DispatchMessageW
		;

	constexpr auto True = TRUE;
	constexpr auto False = FALSE;

	[[nodiscard]]
	constexpr auto ToRgb(unsigned short red, unsigned short green, unsigned short blue) noexcept -> COLORREF
	{
		return RGB(red, green, blue);
	}

	namespace EditControl
	{
		namespace Styles
		{
			enum
			{
				Left = ES_LEFT,
				Center = ES_CENTER,
				Right = ES_RIGHT,
				Multiline = ES_MULTILINE,
				Uppercase = ES_UPPERCASE,
				Lowercase = ES_LOWERCASE,
				Password = ES_PASSWORD,
				ReadOnly = ES_READONLY,
				WantReturn = ES_WANTRETURN,
				AutoVerticalScroll = ES_AUTOVSCROLL,
				AutoHorizontalScroll = ES_AUTOHSCROLL,
				OEMConvert = ES_OEMCONVERT,
				NoHideSel = ES_NOHIDESEL,
				Number = ES_NUMBER
			};
		}

		namespace Messages
		{
			enum
			{
				SetLimitText = EM_SETLIMITTEXT,
				GetLimitText = EM_GETLIMITTEXT,
				SetReadOnly = EM_SETREADONLY,
				SetPasswordChar = EM_SETPASSWORDCHAR,
				GetPasswordChar = EM_GETPASSWORDCHAR,
				SetSelection = EM_SETSEL,
				ReplaceSelection = EM_REPLACESEL,
				GetSelection = EM_GETSEL,
				GetLine = EM_GETLINE,
				GetLineCount = EM_GETLINECOUNT,
			};
		}
	}

	namespace ListView
	{
		namespace Styles
		{
			enum
			{
				AutoVerticalScroll = LVS_AUTOARRANGE | LVS_NOSCROLL | LVS_NOCOLUMNHEADER,
				Report = LVS_REPORT,
				ShowSelAlways = LVS_SHOWSELALWAYS
			};
		}

		namespace ExtendedStyles
		{
			enum
			{
				FullRowSelect = LVS_EX_FULLROWSELECT,
				GridLines = LVS_EX_GRIDLINES,
				DoubleBuffer = LVS_EX_DOUBLEBUFFER
			};
		}

		namespace ColumnFlag
		{
			enum
			{
				Width = LVCF_WIDTH,
				Fmt =  LVCF_FMT,
				Text = LVCF_TEXT,
				Subitem = LVCF_SUBITEM
			};
		}

		namespace ColumnFormat
		{
			enum
			{
				Left = LVCFMT_LEFT,
			};
		}
		
		namespace ItemFlag
		{
			enum
			{
				Text = LVIF_TEXT
			};
		}

		void SetExtendedListViewStyle(HWND hwnd, DWORD exStyle)
		{
			if (hwnd)
				ListView_SetExtendedListViewStyle(hwnd, exStyle);
		}

		void InsertColumn(HWND hwnd, int index, LVCOLUMNW column)
		{
			if (hwnd)
				ListView_InsertColumn(hwnd, index, &column);
		}

		void InsertColumn(HWND hwnd, int index, int cx, const wchar_t* text)
		{
			if (hwnd)
			{
				auto column = LVCOLUMNW{
					.mask = LVCF_WIDTH | LVCF_TEXT,
					.cx = cx,
					.pszText = const_cast<LPWSTR>(text)
				};
				ListView_InsertColumn(hwnd, index, &column);
			}
		}

		void InsertItem(HWND hwnd, LVITEMW item)
		{
			if (hwnd)
				ListView_InsertItem(hwnd, &item);
		}

		void InsertItem(HWND hwnd, int index, int subItem, const wchar_t* text)
		{
			auto item = LVITEMW{
				.mask = LVIF_TEXT,
				.iItem = index,
				.iSubItem = subItem,
				.pszText = const_cast<LPWSTR>(text)
			};
			ListView_InsertItem(hwnd, &item);
		}

		void SetColumnWidth(HWND hwnd, int index, int width)
		{
			if (hwnd)
				ListView_SetColumnWidth(hwnd, index, width);
		}

		[[nodiscard]]
		auto GetColumnCount(HWND hwnd) noexcept -> int
		{
			const auto header = ListView_GetHeader(hwnd);
			return header ? Header_GetItemCount(header) : 0;
		}

		auto SetItemText(HWND hwnd, int row, int column, std::wstring_view text) -> void
		{
			ListView_SetItemText(hwnd, row, column, const_cast<LPWSTR>(text.data()));
		}
	}

	namespace RichEdit
	{
		namespace Styles
		{
			enum
			{
				AutoVerticalScroll = ES_AUTOVSCROLL,
				AutoHorizontalScroll = ES_AUTOHSCROLL,
				Multiline = ES_MULTILINE,
				WantReturn = ES_WANTRETURN,
				ReadOnly = ES_READONLY,
				NoHideSelection = ES_NOHIDESEL,
				AutoVerticalScrollBar = WS_VSCROLL | ES_AUTOVSCROLL,
				AutoHorizontalScrollBar = WS_HSCROLL | ES_AUTOHSCROLL
			};
		}

		namespace Messages
		{
			enum
			{
				SetBackgroundColor = EM_SETBKGNDCOLOR,
				SetReadOnly = EM_SETREADONLY,
				SetLimitText = EM_SETLIMITTEXT,
				GetLimitText = EM_GETLIMITTEXT,
				SetSel = EM_SETSEL,
				GetSel = EM_GETSEL,
				ReplaceSel = EM_REPLACESEL,
				ScrollCaret = EM_SCROLLCARET,
			};
		}
	}

	namespace MessageBoxFlags
	{
		enum
		{
			Ok = MB_OK,
			IconError = MB_ICONERROR,
			IconInformation = MB_ICONINFORMATION,
			IconWarning = MB_ICONWARNING,
			IconQuestion = MB_ICONQUESTION,
			IconStop = MB_ICONSTOP,
			IconExclamation = MB_ICONEXCLAMATION,
		};
	}

	namespace HbmMenu
	{
		constexpr auto PopupClose = Constant<HBMMENU_POPUP_CLOSE>{};
	}

	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-trackpopupmenu
	namespace TrackPopupMenuFlags
	{
		enum
		{
			LeftAlign = TPM_LEFTALIGN,
			CenterAlign = TPM_CENTERALIGN,
			RightAlign = TPM_RIGHTALIGN,

			BottomAlign = TPM_BOTTOMALIGN,
			TopAlign = TPM_TOPALIGN,
			VCenterAlign = TPM_VCENTERALIGN,

			NoAnimate = TPM_NOANIMATION,
			NoNotify = TPM_NONOTIFY,
			LeftButton = TPM_LEFTBUTTON,
			RightButton = TPM_RIGHTBUTTON,
			ReturnCommand = TPM_RETURNCMD,
			Horizontal = TPM_HORIZONTAL,

			HorNegAnimation = TPM_HORNEGANIMATION,
			HorPosAnimation = TPM_HORPOSANIMATION,
			NoAnimation = TPM_NOANIMATION,
			VerNegAnimation = TPM_VERNEGANIMATION,
			VerPosAnimation = TPM_VERPOSANIMATION,
		};
	}

	namespace MenuInfoMask
	{
		enum : unsigned
		{
			Style = MIM_STYLE,
			MaxHeight = MIM_MAXHEIGHT,
			BackgroundColor = MIM_BACKGROUND,
			HelpId = MIM_HELPID,
			Metrics = MIM_MENUDATA,
			ApplyToSubMenus = MIM_APPLYTOSUBMENUS
		};
	}

	namespace MenuItemInfoMask
	{
		enum
		{
			Bitmap = MIIM_BITMAP
		};
	}
	
	namespace MenuFlags
	{
		enum
		{
			ByPosition = MF_BYPOSITION,
			ByCommand = MF_BYCOMMAND,
			String = MF_STRING,
			Separator = MF_SEPARATOR,
			Popup = MF_POPUP,
			Checked = MF_CHECKED,
			Unchecked = MF_UNCHECKED,
		};
	}

	[[nodiscard]]
	constexpr auto Succeeded(HRESULT result) noexcept -> bool
	{
		return SUCCEEDED(result);
	}
	[[nodiscard]]
	constexpr auto Failed(HRESULT result) noexcept -> bool
	{
		return FAILED(result);
	}

	enum class WindowSizeType
	{
		Restored = SIZE_RESTORED,
		Minimized = SIZE_MINIMIZED,
		Maximized = SIZE_MAXIMIZED
	};

	[[nodiscard]]
	constexpr auto HiWord(auto value) noexcept -> unsigned
	{
		return HIWORD(value);
	}
	[[nodiscard]]
	constexpr auto LoWord(auto value) noexcept -> unsigned
	{
		return LOWORD(value);
	}

	namespace StockBrushes
	{
		enum
		{
			WhiteBrush = WHITE_BRUSH,
			GrayBrush = GRAY_BRUSH,
		};
	}

	constexpr auto SystemFont = SYSTEM_FONT;

	namespace GetAncestorFlags
	{
		enum
		{
			Parent = GA_PARENT,
			Root = GA_ROOT,
			RootOwner = GA_ROOTOWNER
		};
	}

	constexpr auto DefaultCharset = DEFAULT_CHARSET;
	constexpr auto SpiGetNonClientMetrics = SPI_GETNONCLIENTMETRICS;

	namespace ShowWindowFlags
	{
		enum
		{
			Show = SW_SHOW,
			Hide = SW_HIDE,
			ShowNormal = SW_SHOWNORMAL,
		};
	}

	namespace SetWindowPosFlags
	{
		enum
		{
			NoZOrder = SWP_NOZORDER,
			NoActivate = SWP_NOACTIVATE
		};
	}

	namespace NotificationCodes
	{
		enum
		{
			Clicked = NM_CLICK
		};
	}

	namespace StatusBar
	{
		enum Styles
		{
			SizeGrip = SBARS_SIZEGRIP,
			ToolTips = SBARS_TOOLTIPS,
		};

		enum Messages
		{
			SetParts = SB_SETPARTS,
			GetParts = SB_GETPARTS,
			SetText = SB_SETTEXTW,
			GetText = SB_GETTEXTW,
			SetTextLength = SB_GETTEXTLENGTHW,
			GetTextLength = SB_GETTEXTLENGTHW,
			SetIcon = SB_SETICON,
			GetIcon = SB_GETICON,
			SetTipText = SB_SETTIPTEXTW,
			GetTipText = SB_GETTIPTEXTW,
		};
	}

	namespace OutPrecision
	{
		enum
		{
			OutOutlinePrecision = OUT_OUTLINE_PRECIS
		};
	}

	namespace ClipPrecision
	{
		enum
		{
			DefaultPrecision = CLIP_DEFAULT_PRECIS
		};
	}

	namespace FontQuality
	{
		enum
		{
			ClearType = CLEARTYPE_QUALITY
		};
	}

	namespace Pitch
	{
		enum
		{
			Variable = VARIABLE_PITCH
		};
	}

	namespace FontFamily
	{
		enum
		{
			Swiss = FF_SWISS
		};
	}

	namespace FontWeight
	{
		enum
		{
			Normal = FW_NORMAL
		};
	}

	namespace WindowClasses
	{
		constexpr auto ProgressBar = PROGRESS_CLASS;
		constexpr auto Button = WC_BUTTON;
		constexpr auto Static = WC_STATIC;
		constexpr auto ListView = WC_LISTVIEW;
		constexpr auto StatusBar = STATUSCLASSNAMEW;
		constexpr auto TrackBar = TRACKBAR_CLASS;
		constexpr auto LinkLabel = WC_LINK;
		constexpr auto LegacyRichEdit = RICHEDIT_CLASS;
		constexpr auto RichEdit = MSFTEDIT_CLASS;
		constexpr auto Edit = WC_EDIT;
	}

	namespace Button
	{
		enum Styles
		{
			DefPushButton = BS_DEFPUSHBUTTON,
			PushButton = BS_PUSHBUTTON,
			GroupBox = BS_GROUPBOX,
		};
	}

	namespace ProgressBar
	{
		enum Styles
		{
			Smooth = PBS_SMOOTH,
			Vertical = PBS_VERTICAL,
			Marquee = PBS_MARQUEE,
		};

		namespace Messages
		{
			enum
			{
				SetRange = PBM_SETRANGE32,
				SetPos = PBM_SETPOS,
				SetStep = PBM_SETSTEP,
				StepIt = PBM_STEPIT,
				SetMarquee = PBM_SETMARQUEE,
				GetPos = PBM_GETPOS,
				GetRange = PBM_GETRANGE,
				GetStep = PBM_GETSTEP,
				GetState = PBM_GETSTATE,
				SetState = PBM_SETSTATE,
				DeltaPos = PBM_DELTAPOS,
			};
		}

		namespace States
		{
			enum
			{
				Normal = PBST_NORMAL,
				Error = PBST_ERROR,
				Paused = PBST_PAUSED
			};
		}
	}

	namespace ErrorCodes
	{
		enum
		{
			ClassAlreadyExists = ERROR_CLASS_ALREADY_EXISTS
		};
	}

	namespace WindowMessages
	{
		enum
		{
			Create = WM_CREATE,
			Destroy = WM_DESTROY,
			Close = WM_CLOSE,
			Command = WM_COMMAND,
			Paint = WM_PAINT,
			Notify = WM_NOTIFY,
			StaticControlColor = WM_CTLCOLORSTATIC,
			NonClientCreate = WM_NCCREATE,
			NonClientDestroy = WM_NCDESTROY,
			ExitSizeMove = WM_EXITSIZEMOVE,
			Size = WM_SIZE,
			SetFont = WM_SETFONT,
			DpiChanged = WM_DPICHANGED,
			DpiChangedBeforeParent = WM_DPICHANGED_BEFOREPARENT,
			DpiChangedAfterParent = WM_DPICHANGED_AFTERPARENT,
			EraseBackground = WM_ERASEBKGND,
			ContextMenu = WM_CONTEXTMENU,
			GetFont = WM_GETFONT,

			UnhandledException = WM_APP + 1,
			ReflectedCommand,
			ReflectedNotify,
			ReflectedStaticControlColor
		};
	}

	namespace WindowStyles
	{
		enum
		{
			OverlappedWindow = WS_OVERLAPPEDWINDOW,
			Child = WS_CHILD,
			Visible = WS_VISIBLE,
			Disabled = WS_DISABLED,
			ClipChildren = WS_CLIPCHILDREN,
			ClipSiblings = WS_CLIPSIBLINGS,
			VScroll = WS_VSCROLL,
		};
	}

	namespace WindowStylesExtended
	{
		enum
		{
			WindowEdge = WS_EX_WINDOWEDGE,
			ClientEdge = WS_EX_CLIENTEDGE,
			ThickFrame = WS_THICKFRAME,
		};
	}

	namespace CreateWindowConstants
	{
		constexpr auto UseDefault = CW_USEDEFAULT;
	}

	constexpr auto IdcArrow = Constant<IDC_ARROW>{};
	constexpr auto ColorWindow = COLOR_WINDOW;

	namespace Gwl
	{
		enum
		{
			Style = GWL_STYLE
		};
	}

	namespace  Gwlp
	{
		enum
		{
			UserData = GWLP_USERDATA
		};
	}

	namespace FormatMessageFlags
	{
		enum
		{
			AllocateBuffer = FORMAT_MESSAGE_ALLOCATE_BUFFER,
			FromSystem = FORMAT_MESSAGE_FROM_SYSTEM,
			IgnoreInserts = FORMAT_MESSAGE_IGNORE_INSERTS
		};
	}
}
