#include <iostream>

#include <fstream>
#include <string>
#include <algorithm>
#include <cctype>
#include <iomanip>

struct cpudata{
	std::string model {};
	int cores {};
	float temp {};
};

std::ostream& operator<<(std::ostream& os,const cpudata& cpu){
	os<<"Model: "<< cpu.model<<"\n";
	os<<"Cores: "<< cpu.cores<<"\n";
	os<<"temp: "<<std::fixed<<std::setprecision(1)<<cpu.temp<<"\n";
	return os;
};

int main(){
	std::string line;
	
	cpudata cpu_data;

	std::ifstream file("/proc/cpuinfo");
	if (file.is_open()){
		while(std::getline(file,line)){
			line.erase(std::remove_if(line.begin(),line.end(),
						[](char c){return std::isspace(c);}
						),line.end());

			size_t seperator = line.find(':');
			std::string key = line.substr(0,seperator);
			if (key == "Model"){
				cpu_data.model = line.substr(seperator+1);
			}
			if (key== "processor"){
				cpu_data.cores += 1;
			}

		}
		file.close();
	}

	std::ifstream file2("/sys/class/thermal/thermal_zone0/temp");
	if (file2.is_open()){
		std::getline(file2,line);
		cpu_data.temp = std::stoi(line)/1000.0f;
	}
	else std::cout<< "failed to open file";
	std::cout<<cpu_data;
	return 0;

};
