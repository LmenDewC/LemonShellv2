#include<vector>
#include<string>
#include<fstream>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;

int main(){
	ifstream file;
	file.open("/data/data/com.termux/files/home/kai/lsh/tmp/commandArg.txt");
	string buffer;
	string sentence;
	while(getline(file,buffer)){
		sentence=buffer;
	}
	file.close();
	ofstream file2;
	file2.open("/data/data/com.termux/files/home/kai/lsh/tmp/returnArg.txt");
	file2<<GREEN<<sentence;
	file2.close();

	
}
