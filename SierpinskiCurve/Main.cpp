#include "wtaPoint.hpp"

constexpr auto MARGIN(20l);
constexpr auto DEPTH(5u);

void DrawSierpinskiCurve(HDC hdc, const wta::iPoint_t& start, const wta::iPoint_t& end, UINT depth, bool horizontal)
{
	if(depth)
	{
		const auto p0(end - start);
		const wta::iPoint_t p1(p0.sub(), p0.sum());
		const auto p2(p1 / 2);
		const auto p3(p2 + start);
		const wta::iPoint_t p4(p3.getx() + p0.gety(), p3.gety() - p0.getx());

		DrawSierpinskiCurve(hdc, start, p3, depth - 1, !horizontal);
		DrawSierpinskiCurve(hdc, p3, p4, depth - 1, horizontal);
		DrawSierpinskiCurve(hdc, p4, end, depth - 1, !horizontal);
	}
	else
	{
		MoveToEx(hdc, start.getx(), start.gety(), nullptr);
		LineTo(hdc, end.getx(), end.gety());
	}
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret{};

	switch(msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if(wParam == VK_ESCAPE)
		{
			PostMessageW(hwnd, WM_CLOSE, wParam, lParam);
		}
		break;

	case WM_PAINT:
	{
		PAINTSTRUCT ps{};
		auto hdc(BeginPaint(hwnd, &ps));

		RECT rc{};
		GetClientRect(hwnd, &rc);

		auto brush(static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
		FillRect(hdc, &rc, brush);

		const wta::iPoint_t LeftTop(rc.left, rc.top);
		const wta::iPoint_t RightBottom(rc.right, rc.bottom);
		const auto dimensions(RightBottom - LeftTop);

		// Доступная область с учётом отступов
		const auto avail(dimensions - 2 * MARGIN);
		const auto size(avail.min());

		// Координаты верхнего левого угла графика
		const auto p0(avail - size);
		const auto p1(p0 / 2);
		const auto p2(p1 + MARGIN);
		const wta::iPoint_t start(p2.getx(), p2.gety() + size / 2);
		const wta::iPoint_t end(p2.getx() + size, p2.gety() + size / 2);

		auto pen(CreatePen(PS_SOLID, 1, wta::WHITE));
		auto oldPen(SelectObject(hdc, pen));

		DrawSierpinskiCurve(hdc, start, end, DEPTH, true);

		SelectObject(hdc, oldPen);
		DeleteObject(pen);
		EndPaint(hwnd, &ps);
		break;
	}

	case WM_SIZE:
		InvalidateRect(hwnd, nullptr, TRUE);
		break;

	default:
		ret = DefWindowProcW(hwnd, msg, wParam, lParam);
	}

	return ret;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
	const WNDCLASSEXW wc
	{
		.cbSize{sizeof(WNDCLASSEXW)},
		.style{CS_HREDRAW | CS_VREDRAW},
		.lpfnWndProc{WindowProc},
		.cbClsExtra{},
		.cbWndExtra{},
		.hInstance{hInstance},
		.hIcon{LoadIconW(nullptr, IDI_APPLICATION)},
		.hCursor{LoadCursorW(nullptr, IDC_ARROW)},
		.hbrBackground{static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH))},
		.lpszMenuName{nullptr},
		.lpszClassName{L"SierpinskiCurveClass"},
		.hIconSm{}
	};

	if(!RegisterClassExW(&wc))
	{
		return EXIT_FAILURE;
	}

	const wta::iPoint_t dimensions(800, 600);
	auto hwnd(CreateWindowExW(0, wc.lpszClassName, L"Sierpinski Curve", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		dimensions.getx(), dimensions.gety(), nullptr, nullptr, hInstance, nullptr));

	if(!hwnd)
	{
		return EXIT_FAILURE;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	MSG msg{};

	while(GetMessageW(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return static_cast<int>(msg.wParam);
}
