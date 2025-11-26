#include "Functions.h"
std::string Function::GetTimeHMSS()
{
	// get current time
	auto now = std::chrono::system_clock::now();
	std::time_t t = std::chrono::system_clock::to_time_t(now);

	// localtime_s saft
	std::tm localTm{};
	localtime_s(&localTm, &t);

	char buffer[16];
	std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &localTm);

	return buffer;
}
bool Function::printSlogan()
{
	std::cout << R"(
  _____                _  ___     _ _  __      
 |  __ \              | |/ / |   | (_)/ _|     
 | |__) |___  ___  ___| ' /| |__ | |_| |_ __ _ 
 |  _  // _ \/ __|/ _ \  < | '_ \| | |  _/ _` |
 | | \ \ (_) \__ \  __/ . \| | | | | | || (_| |
 |_|  \_\___/|___/\___|_|\_\_| |_|_|_|_| \__,_|
                                               
                                               
	)" << std::endl;
	return true;
}