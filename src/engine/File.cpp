#include "engine/File.h"
#include <fstream>
#include <sstream>
#include <iostream>

std::string yolYap(const std::string& klasor, const std::string& dosya)
{
	return klasor + "/" + dosya;
}

std::string dosyaOku(const std::string& yol)
{
	std::ifstream dosya(yol);
	if (!dosya)
	{
		std::cout << "Dosya acilamadi: " << yol << "\n";
		return "";
	}

	std::stringstream icerik;
	icerik << dosya.rdbuf();
	return icerik.str();
}