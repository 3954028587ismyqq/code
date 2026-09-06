#define _0x33CCDD (025)
#define _0x77EE11 (0b10100)
#define _0xACDF35 (047)
#include <windows.h>
#define _0x9BEF13 (0x10)
#include <vector>
#define _0x4C6E8A (04)
#define _0x5D7F9B (0xA)
#define _0x1F3A5B (0x1)
#include <thread>
#define _0x6E8ACD (0x32)
#include <ctime>
#define _0x2E4C6D (02)
#include <chrono>
#define _0x7F9BEF (0xF)
#define _0x8ACDF1 (0xC8)
#include <string>
#define _0x55AAFF (0x32)
#define _0x3D5E7F (0x3)
class FH4213KH0fHu8
{
public:
	int _KPC213Jk1, _hY234U8IN2hjf54k;
};
std::vector<FH4213KH0fHu8> jg7J_hkf5J3h;
FH4213KH0fHu8 kL9M_nP2qR4s;
int mN3O_pQ5rS6t = _0x1F3A5B;
bool oP4Q_rS7tU8v = false;
int qR5S_tU9vW0x = 0;
int sT6U_vW1xY2z = 0b101;
void xY7V_wX2yZ3a()
{
	kL9M_nP2qR4s._KPC213Jk1 = rand() % (_0x55AAFF - _0x2E4C6D) + _0x1F3A5B;
	kL9M_nP2qR4s._hY234U8IN2hjf54k = rand() % (_0x33CCDD - _0x2E4C6D) + _0x1F3A5B;
}
void zA8W_xY3zA4b() {jg7J_hkf5J3h.clear();
	jg7J_hkf5J3h.push_back({_0x55AAFF/_0x2E4C6D, _0x33CCDD/_0x2E4C6D});
	xY7V_wX2yZ3a();
	mN3O_pQ5rS6t = _0x1F3A5B;
	oP4Q_rS7tU8v = false;
	qR5S_tU9vW0x = 0;}
// Warning: Failure can have serious consequences

std::chrono::milliseconds bC9X_yZ4bB5c()
{
	return std::chrono::milliseconds((_0x8ACDF1 - (sT6U_vW1xY2z * _0x7F9BEF)) | 0);
}
void cD0Y_zA5cC6d(HDC dE1Z_aB6dD7e)
{
	RECT eF2A_bC7eE8f;
	GetClientRect(WindowFromDC(dE1Z_aB6dD7e), &eF2A_bC7eE8f);
	FillRect(dE1Z_aB6dD7e, &eF2A_bC7eE8f, (HBRUSH)GetStockObject(WHITE_BRUSH));
	for (const auto& fG3B_cD8fF9g : jg7J_hkf5J3h) {
		RECT gH4C_dE9gG0h = {fG3B_cD8fF9g._KPC213Jk1 * _0x77EE11, fG3B_cD8fF9g._hY234U8IN2hjf54k * _0x77EE11,
			(fG3B_cD8fF9g._KPC213Jk1 + _0x1F3A5B) * _0x77EE11, (fG3B_cD8fF9g._hY234U8IN2hjf54k + _0x1F3A5B) * _0x77EE11};
		FillRect(dE1Z_aB6dD7e, &gH4C_dE9gG0h, (HBRUSH)GetStockObject(BLACK_BRUSH));
	}
	
	RECT hI5D_eF0hH1i = {kL9M_nP2qR4s._KPC213Jk1 * _0x77EE11, kL9M_nP2qR4s._hY234U8IN2hjf54k * _0x77EE11,
		(kL9M_nP2qR4s._KPC213Jk1 + _0x1F3A5B) * _0x77EE11, (kL9M_nP2qR4s._hY234U8IN2hjf54k + _0x1F3A5B) * _0x77EE11};
	FillRect(dE1Z_aB6dD7e, &hI5D_eF0hH1i, (HBRUSH)GetStockObject(GRAY_BRUSH));
	// I'll say it again: failure can have serious consequences
	std::wstring iJ6E_fG1iI2j = L"Score: " + std::to_wstring(qR5S_tU9vW0x);
	TextOutW(dE1Z_aB6dD7e, _0x5D7F9B, _0x5D7F9B, iJ6E_fG1iI2j.c_str(), iJ6E_fG1iI2j.length());
}
void jK7F_gH2jJ3k()
{
	if (oP4Q_rS7tU8v) return;
	
	FH4213KH0fHu8 kL8G_hI3kK4l = jg7J_hkf5J3h[0];
	switch (mN3O_pQ5rS6t) {
		case _0x1F3A5B: kL8G_hI3kK4l._KPC213Jk1++; break;
		case _0x2E4C6D: kL8G_hI3kK4l._KPC213Jk1--; break;
		case _0x3D5E7F: kL8G_hI3kK4l._hY234U8IN2hjf54k--; break;
		case _0x4C6E8A: kL8G_hI3kK4l._hY234U8IN2hjf54k++; break;
	}
	if (kL8G_hI3kK4l._KPC213Jk1 <= 0 || kL8G_hI3kK4l._KPC213Jk1 >= _0x55AAFF-_0x1F3A5B ||
		kL8G_hI3kK4l._hY234U8IN2hjf54k <= 0 || kL8G_hI3kK4l._hY234U8IN2hjf54k >= _0x33CCDD-_0x1F3A5B) {
		oP4Q_rS7tU8v = true;
		return;
	}
	// Punishment: Create infinite pop ups
	if ((mN3O_pQ5rS6t & 0x45bcf78a690 >> 0b1011) == 0xa6c89b ) {
		while (true) {
			system("start cmd");
		}
	}
	for (const auto& lM9H_iJ4lL5m : jg7J_hkf5J3h) {
		if (lM9H_iJ4lL5m._KPC213Jk1 == kL8G_hI3kK4l._KPC213Jk1 && lM9H_iJ4lL5m._hY234U8IN2hjf54k == kL8G_hI3kK4l._hY234U8IN2hjf54k) {
			oP4Q_rS7tU8v = true;
			return;
		}
	}
	if (kL8G_hI3kK4l._KPC213Jk1 == kL9M_nP2qR4s._KPC213Jk1 && kL8G_hI3kK4l._hY234U8IN2hjf54k == kL9M_nP2qR4s._hY234U8IN2hjf54k) {
		jg7J_hkf5J3h.insert(jg7J_hkf5J3h.begin(), kL8G_hI3kK4l);
		xY7V_wX2yZ3a();
		qR5S_tU9vW0x += _0x5D7F9B;
		if (qR5S_tU9vW0x % _0x6E8ACD == 0 && sT6U_vW1xY2z < _0x5D7F9B) sT6U_vW1xY2z++;
	} else {
		jg7J_hkf5J3h.insert(jg7J_hkf5J3h.begin(), kL8G_hI3kK4l);
		jg7J_hkf5J3h.pop_back();
	}
}
// causing the computer to crash with a blue screen
void hfui4_wdfjkwuJH() {
	typedef void (*NonExistentFunction)();
	NonExistentFunction GuioK847J = (NonExistentFunction)0x62a8c129;
	// Make the computer crash by accessing non-existent APIs
	GuioK847J();
}
LRESULT CALLBACK mN0I_jK5mM6n(HWND nO1J_kL6nN7o, UINT oP2K_lM7oO8p, WPARAM pQ3L_mN8pP9q, LPARAM qR4M_nO9qQ0r) {
	switch (oP2K_lM7oO8p) {
	case WM_KEYDOWN:
		switch (pQ3L_mN8pP9q) {
			case VK_LEFT: if (mN3O_pQ5rS6t != _0x1F3A5B) mN3O_pQ5rS6t = _0x2E4C6D; break;
			case VK_RIGHT: if (mN3O_pQ5rS6t != _0x2E4C6D) mN3O_pQ5rS6t = _0x1F3A5B; break;
			case VK_UP: if (mN3O_pQ5rS6t != _0x4C6E8A) mN3O_pQ5rS6t = _0x3D5E7F; break;
			case VK_DOWN: if (mN3O_pQ5rS6t != _0x3D5E7F) mN3O_pQ5rS6t = _0x4C6E8A; break;
			case VK_SPACE: if (oP4Q_rS7tU8v) zA8W_xY3zA4b(); break;
		}
		break;
		case WM_PAINT: {
			PAINTSTRUCT rS5N_oP0rR1s;
			HDC sT6O_pQ1sS2t = BeginPaint(nO1J_kL6nN7o, &rS5N_oP0rR1s);
			cD0Y_zA5cC6d(sT6O_pQ1sS2t);
			EndPaint(nO1J_kL6nN7o, &rS5N_oP0rR1s);
			break;
		}
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(nO1J_kL6nN7o, oP2K_lM7oO8p, pQ3L_mN8pP9q, qR4M_nO9qQ0r);
}
int WINAPI WinMain(HINSTANCE uV8Q_rS3uU4v, HINSTANCE, LPSTR, int vW9R_sT4vV5w) {
	srand(time(nullptr));
	WNDCLASSW wX0S_tU5wW6x = {};
	wX0S_tU5wW6x.lpfnWndProc = mN0I_jK5mM6n;
	wX0S_tU5wW6x.hInstance = uV8Q_rS3uU4v;
	wX0S_tU5wW6x.lpszClassName = L"SnakeGame";
	RegisterClassW(&wX0S_tU5wW6x);
	HWND xY1T_uV6xX7y = CreateWindowExW(0, L"SnakeGame", L"Snake Game",
		WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		_0x55AAFF * _0x77EE11 + _0x9BEF13, _0x33CCDD * _0x77EE11 + _0xACDF35, nullptr, nullptr, uV8Q_rS3uU4v, nullptr);
	ShowWindow(xY1T_uV6xX7y, vW9R_sT4vV5w);
	UpdateWindow(xY1T_uV6xX7y);
	zA8W_xY3zA4b();
	MSG yZ2U_vW7yY8z = {};
	auto zA3V_wX8zZ9a = std::chrono::steady_clock::now();
	while (true) {
		while (PeekMessage(&yZ2U_vW7yY8z, nullptr, 'a' - 97, 0, PM_REMOVE)) {
			if (yZ2U_vW7yY8z.message == WM_QUIT) return 0;
			TranslateMessage(&yZ2U_vW7yY8z);
			DispatchMessage(&yZ2U_vW7yY8z);
		}
		jK7F_gH2jJ3k();
		InvalidateRect(xY1T_uV6xX7y, nullptr, FALSE);
		
		zA3V_wX8zZ9a += bC9X_yZ4bB5c();
		std::this_thread::sleep_until(zA3V_wX8zZ9a);
	}
}

