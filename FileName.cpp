#if 1
#include <iostream>
#define  _use_math_defines
#include <cmath>
#include <cstdint>

#include <vector>
#include <fstream>

#include <conio.h>

#include <Windows.h>
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")

#define FileName "test.wav" 

double Tranceform(std::intmax_t Theta) {

	double PI = 3.14159265357164;

	auto X = std::sin((Theta / 360.0) * PI * 2);
	auto Y = std::cos((Theta / 360.0) * PI * 2);


	return std::hypot(X, Y);

}

bool WriteWaveFile(std::intmax_t Bit, std::intmax_t Hz, std::intmax_t Channel, const std::vector<std::int8_t>& Data) {


	std::ofstream ofs(FileName, std::ios::binary);
	char RIFF[] = "RIFF";
	std::intmax_t CSize = 44 + Data.size()-8;

	char WAVE[] = "WAVE";

	char fmt[] = "fmt ";

	std::int32_t Tmp32 = -1;
	std::int16_t Tmp16 = -1;
	char data[] = "data";

	ofs.write(RIFF, 4);
	ofs.write((const char*)&CSize, 4);
	ofs.write(WAVE, 4);
	ofs.write(fmt, 4);
	Tmp32 = 16;
	ofs.write((const char*)&Tmp32, 4);
	Tmp16 = 1;
	ofs.write((const char*)&Tmp16, 2);
	ofs.write((const char*)&Channel, 2);
	ofs.write((const char*)&Hz, 4);
	Tmp32 = Data.size()/(Data.size() / Hz);
	ofs.write((const char*)&Tmp32, 4);
	Tmp16 = (Channel * Bit) / 8;
	ofs.write((const char*)&Tmp16, 2);
	Tmp16 = 8;
	ofs.write((const char*)&Tmp16, 2);

	ofs.write(data, 4);
	Tmp32 = Data.size();
	ofs.write((const char*)&Tmp32, 4);
	ofs.write((const char*)Data.data(),Data.size());

	return true;

}

int Key() {
	if (_kbhit()) {
		return _getch();
	}

	return -1;
}

std::vector<std::int8_t> Gennerate_at1sec(std::intmax_t L,std::intmax_t Hz, std::intmax_t DTheta) {
	std::vector<std::int8_t> Data;

	for (std::intmax_t i = 0; i < Hz; i++) {
		Data.push_back(Tranceform(DTheta * i) * L);
	}

	return Data;
}

int main() {

	std::intmax_t Hz=220;
	std::intmax_t Bit = 8;
	std::intmax_t Sec = 3;
	std::intmax_t Len = Hz * Sec;
	std::intmax_t DTheta = 20;
	std::intmax_t R = 128;

	std::intmax_t HZ = 220;

	auto D = Gennerate_at1sec(127, HZ, 360 / HZ);

	WriteWaveFile(Bit, HZ, 1, D);

	int K = -1;

	while ((K = Key()) != 27) {
		if (K == 'j') {
			std::cout << "Gen!" << std::endl;
			auto D = Gennerate_at1sec(127, HZ, 360 / HZ);
			WriteWaveFile(Bit, HZ, 1, D);
		//	Sleep(Sec * 1000);
			std::cout << "Gen! End" << std::endl; 
		}

		if (K == ' ') {	
			std::cout << "Play!" << std::endl;
			if (PlaySound(TEXT(FileName), NULL, SND_FILENAME | SND_SYNC) == FALSE) {
				std::cout << "NotPlayed!" << std::endl;
			};
			std::cout << "Play! End" << std::endl;
		//	Sleep(Sec * 1000); 
		}
	}



	return 0;

}

#else

#endif