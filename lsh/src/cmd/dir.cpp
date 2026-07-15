#include<fstream>
#include<string>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;

int main(){
	string buffer;
	ifstream parentAddress;
	parentAddress.open("/data/data/com.termux/files/home/kai/lsh/data/parentAddress.txt");
	string p_add;
	while(getline(parentAddress,buffer)){
		p_add=buffer;
	}
	buffer.clear();
	parentAddress.close();

	ofstream file2;
	file2.open("/data/data/com.termux/files/home/kai/lsh/tmp/returnArg.txt");
	file2<<BLUE<<p_add;
	file2.close();
}
