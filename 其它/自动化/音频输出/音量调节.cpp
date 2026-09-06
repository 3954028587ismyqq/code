#include <Windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <iostream>
using namespace std;

class SystemVolume {
public:
	SystemVolume() {
		CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
		CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL,
		                 __uuidof(IMMDeviceEnumerator), (void**)&pEnum);
		pEnum->GetDefaultAudioEndpoint(eRender, eConsole, &pDevice);
		pDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, NULL,
		                  (void**)&pVolume);
	}

	~SystemVolume() {
		if (pVolume) pVolume->Release();
		if (pDevice) pDevice->Release();
		if (pEnum) pEnum->Release();
		CoUninitialize();
	}

	// 获取音量 0.0~1.0
	float GetVolume() {
		float vol = 0.0f;
		if (pVolume) pVolume->GetMasterVolumeLevelScalar(&vol);
		return vol;
	}

	// 设置音量 0.0~1.0
	void SetVolume(float vol) {
		if (pVolume) pVolume->SetMasterVolumeLevelScalar(vol, NULL);
	}

	bool IsMuted() {
		BOOL mute = FALSE;
		if (pVolume) pVolume->GetMute(&mute);
		return mute;
	}

	void SetMute(bool mute) {
		if (pVolume) pVolume->SetMute(mute, NULL);
	}

private:
	IMMDeviceEnumerator* pEnum = nullptr;
	IMMDevice* pDevice = nullptr;
	IAudioEndpointVolume* pVolume = nullptr;
};
int main() {
	SystemVolume volume;
	float f, v;
//	f = 0.01;
//	while (1) {
//		v = volume.GetVolume();
//		if (v + f > 1 || v + f < 0) f *= -1;
//		volume.SetVolume(v + f);
//		Sleep(10);
//	}
	while (1) {
		v = volume.GetVolume();
		volume.SetVolume(1 - v);
		Sleep(10);
	}
	return 0;
}

