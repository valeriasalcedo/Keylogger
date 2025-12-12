#define UNICODE
#define _UNICODE
#include <windows.h>
#include <string>
#include <fstream>
#include <cstdio>

static const wchar_t* APP_TITLE = L"App";
static const char*    LOG_PATHA = "C:\\temp\\pulsaciones.txt";

enum View { VIEW_LOGIN, VIEW_DASH };
static View g_view = VIEW_LOGIN;

// Controles
static HWND hUser=nullptr, hPass=nullptr, hLoginBtn=nullptr;
static HWND hCmd=nullptr, hSendBtn=nullptr, hOut=nullptr, hLogoutBtn=nullptr;

static std::wstring nowUTC() {
  SYSTEMTIME st; GetSystemTime(&st);
  wchar_t buf[64];
  _snwprintf(buf, 64, L"%04d-%02d-%02d %02d:%02d:%02d",
    st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
  return buf;
}

static void ensureTempDir() {
  CreateDirectoryW(L"C:\\temp", NULL);
}

static void logLine(const std::wstring& type, const std::wstring& msg) {
  ensureTempDir();

  auto toNarrow = [](const std::wstring& w) {
    std::string s;
    s.reserve(w.size());
    for (wchar_t c : w) s.push_back((c <= 0x7F) ? (char)c : '?');
    return s;
  };

  std::ofstream f(LOG_PATHA, std::ios::app);
  f << toNarrow(nowUTC()) << "|" << toNarrow(type) << "|" << toNarrow(msg) << "\n";
}

static std::wstring getText(HWND h) {
  int len = GetWindowTextLengthW(h);
  std::wstring s;
  s.resize(len);
  if (len > 0) {
    GetWindowTextW(h, &s[0], len + 1);
  }
  return s;
}

static void setText(HWND h, const std::wstring& s) {
  SetWindowTextW(h, s.c_str());
}

static void appendOut(const std::wstring& line) {
  std::wstring cur = getText(hOut);
  if (!cur.empty()) cur += L"\r\n";
  cur += line;
  setText(hOut, cur);
}

static void destroyAllControls() {
  HWND kids[] = { hUser, hPass, hLoginBtn, hCmd, hSendBtn, hOut, hLogoutBtn };
  for (HWND k : kids) if (k) DestroyWindow(k);
  hUser = hPass = hLoginBtn = hCmd = hSendBtn = hOut = hLogoutBtn = nullptr;
}

static void buildLogin(HWND hwnd) {
  destroyAllControls();
  g_view = VIEW_LOGIN;

  CreateWindowW(L"STATIC", L"Usuario:", WS_CHILD | WS_VISIBLE,
    30, 40, 120, 24, hwnd, NULL, NULL, NULL);

  hUser = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER,
    150, 40, 240, 24, hwnd, (HMENU)101, NULL, NULL);

  CreateWindowW(L"STATIC", L"Clave:", WS_CHILD | WS_VISIBLE,
    30, 80, 120, 24, hwnd, NULL, NULL, NULL);

  hPass = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_PASSWORD,
    150, 80, 240, 24, hwnd, (HMENU)102, NULL, NULL);

  hLoginBtn = CreateWindowW(L"BUTTON", L"Iniciar sesión", WS_CHILD | WS_VISIBLE,
    150, 120, 160, 30, hwnd, (HMENU)201, NULL, NULL);

  logLine(L"EVENT", L"Pantalla Login mostrada");
}

static void buildDash(HWND hwnd, const std::wstring& user) {
  destroyAllControls();
  g_view = VIEW_DASH;

  std::wstring welcome = L"Bienvenida, " + user + L" (Laboratorio)";
  CreateWindowW(L"STATIC", welcome.c_str(), WS_CHILD | WS_VISIBLE,
    30, 20, 500, 24, hwnd, NULL, NULL, NULL);

  hLogoutBtn = CreateWindowW(L"BUTTON", L"Cerrar sesión", WS_CHILD | WS_VISIBLE,
    420, 15, 130, 28, hwnd, (HMENU)301, NULL, NULL);

  CreateWindowW(L"STATIC", L"Comando (STDIN simulado):", WS_CHILD | WS_VISIBLE,
    30, 60, 220, 20, hwnd, NULL, NULL, NULL);

  hCmd = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER,
    30, 85, 400, 26, hwnd, (HMENU)103, NULL, NULL);

  hSendBtn = CreateWindowW(L"BUTTON", L"Enviar", WS_CHILD | WS_VISIBLE,
    440, 85, 110, 26, hwnd, (HMENU)302, NULL, NULL);

  CreateWindowW(L"STATIC", L"Salida (STDOUT simulado):", WS_CHILD | WS_VISIBLE,
    30, 125, 220, 20, hwnd, NULL, NULL, NULL);

  hOut = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE |
    ES_AUTOVSCROLL | WS_VSCROLL | ES_READONLY,
    30, 150, 520, 200, hwnd, (HMENU)104, NULL, NULL);

  appendOut(L"Sesión iniciada. Comandos: help, status, list, clear");
  logLine(L"EVENT", L"Pantalla Dashboardmostrada");
}



static void onLogin(HWND hwnd) {
  std::wstring user = getText(hUser);
  std::wstring pass = getText(hPass);

  if (user == L"admin" && pass == L"1234") {
    logLine(L"EVENT", L"Login exitoso: " + user);
    buildDash(hwnd, user);
  } else {
    logLine(L"EVENT", L"Login fallido: " + user);
    MessageBoxW(hwnd, L"Credenciales inválidas.\nUsa admin / 1234", L"Login", MB_ICONWARNING);
  }
}

static void onSendCommand() {
  std::wstring cmd = getText(hCmd);
  if (cmd.empty()) return;

  logLine(L"STDIN", cmd);

  std::wstring out = processCommand(cmd);

  if (out == L"__CLEAR__") {
    setText(hOut, L"");
    logLine(L"STDOUT", L"[pantalla limpiada]");
  } else {
    appendOut(L"> " + cmd);
    appendOut(out);
    logLine(L"STDOUT", out);
  }

  setText(hCmd, L"");
  SetFocus(hCmd);
}

static void onLogout(HWND hwnd) {
  logLine(L"EVENT", L"Logout");
  buildLogin(hwnd);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  switch (msg) {
    case WM_CREATE:
      buildLogin(hwnd);
      return 0;

    case WM_COMMAND: {
      int id = LOWORD(wParam);
      if (id == 201) onLogin(hwnd);
      else if (id == 302) onSendCommand();
      else if (id == 301) onLogout(hwnd);
      return 0;
    }

    case WM_DESTROY:
      logLine(L"EVENT", L"Aplicacion cerrada");
      PostQuitMessage(0);
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
  const wchar_t CLASS_NAME[] = L"LAB_APP_CLASS";

  WNDCLASSW wc{};
  wc.lpfnWndProc = WndProc;
  wc.hInstance = hInst;
  wc.lpszClassName = CLASS_NAME;
  wc.hCursor = LoadCursor(NULL, IDC_ARROW);

  RegisterClassW(&wc);

  HWND hwnd = CreateWindowExW(
    0, CLASS_NAME, APP_TITLE,
    WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
    CW_USEDEFAULT, CW_USEDEFAULT, 600, 420,
    NULL, NULL, hInst, NULL
  );

  if (!hwnd) return 0;

  ShowWindow(hwnd, nCmdShow);
  UpdateWindow(hwnd);

  MSG msg{};
  while (GetMessageW(&msg, NULL, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  return 0;
}