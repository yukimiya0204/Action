#include "WinApp.h"
#include "Application.h"
#include "SceneManager.h"

//#include "CollisionManager.h"

#include <windowsx.h>



BOOL isRequestedFullscreen = false;
BOOL isFullscreen = false;
BOOL isRequestedResize = false;
BOOL willBeGameStart = false;

WinApplication::WinApplication() {
}

WinApplication::~WinApplication() = default;

WinApplication& WinApplication::GetInstance() {
	static WinApplication instance;
	return instance;
}

LRESULT WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
	WinApplication& winApp = WinApplication::GetInstance();
	SceneManager* sceneManager = winApp.GetSceneManager();
	if (!sceneManager) {
		return DefWindowProc(hwnd, msg, wparam, lparam);
	}
	if (msg == WM_SIZE) {
		if (wparam != SIZE_MINIMIZED) {     
			isRequestedResize = true;
		}
		return 0;
	}

	

	return DefWindowProc(hwnd, msg, wparam, lparam);
}

void WinApplication::CreateGameWindow(HWND& hwnd, WNDCLASSEX& windowClass) {
	HINSTANCE hInstance = GetModuleHandle(nullptr);

	// ウィンドウクラスの設定
	windowClass.cbSize = sizeof(WNDCLASSEX);
	windowClass.lpfnWndProc = (WNDPROC)WindowProc;
	windowClass.lpszClassName = _T("GameWindowClass");
	windowClass.hInstance = GetModuleHandle(0);
	RegisterClassEx(&windowClass);

	RECT wrc = { 0, 0, _screen.width, _screen.height };
	AdjustWindowRect(&wrc, WS_OVERLAPPEDWINDOW, false);

	// ウィンドウの作成
	hwnd = CreateWindow(
		windowClass.lpszClassName,
		_windowTitle.c_str(),
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT,
		wrc.right - wrc.left, wrc.bottom - wrc.top,
		nullptr, nullptr, hInstance, nullptr
	);

}

void WinApplication::InitMouse(HWND& hwnd) {
	RAWINPUTDEVICE rid;
	rid.usUsagePage = 0x01;
	rid.usUsage = 0x02;
	rid.dwFlags = 0;
	rid.hwndTarget = hwnd;
	if (RegisterRawInputDevices(&rid, 1, sizeof(rid)) == FALSE) {
		GetLastError();
	}
}

bool WinApplication::Init() {
	// ウィンドウの初期化
	CreateGameWindow(_hwnd, _windowClass);
	InitMouse(_hwnd);

	_app = new Application(_hwnd, _screen, _windowTitle);
	g_app = _app;
	if (!g_app->Init()) return false;

	//PathMap::Init("elekibear", { "assets" });
	//FileMap::Init();

	_sceneManager = new SceneManager();
	g_sceneManager = _sceneManager;
	_sceneManager->Init();

	return true;
}

void WinApplication::Update() {

}

void WinApplication::Run() {
	ShowWindow(_hwnd, SW_SHOW);
	MSG msg{};
	while (true) {
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) {
				return;
			}
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		if (isRequestedFullscreen) {
			isRequestedFullscreen = false;
			auto swapChain = _app->GetSwapChain();
			swapChain->GetFullscreenState(&isFullscreen, nullptr);
			swapChain->SetFullscreenState(!isFullscreen, nullptr);
			isRequestedResize = true;
		}

		if (isRequestedResize) {
			isRequestedResize = false;
			if (!_app->ResizeBackBuffer()) assert(0);
		}

		if (_sceneManager->IsMenuSceneActive()) {
			_sceneManager->GetMenuScene()->Update();
			_sceneManager->GetMenuScene()->Draw();
		}
		

	}
}

void WinApplication::Terminate() {
	DestroyWindow(_hwnd);
	UnregisterClass(_windowClass.lpszClassName, _windowClass.hInstance);
}

