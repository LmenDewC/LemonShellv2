#include<string>
#include<vector>
#include<fstream>
#include<cstdlib>
#include<filesystem>
using namespace std;
namespace fs=std::filesystem;

int main(){
	ifstream cmd_driver;
	cmd_driver.open("/data/data/com.termux/files/home/kai/lsh/tmp/cmd_driver.txt");
	string cmd_arg;
	string buffer;
	while(getline(cmd_driver,buffer)){
		cmd_arg=buffer;
	}
	vector<string>arg;
	string tkn;
	for(int i=0;i<cmd_arg.size();i++){
		if(cmd_arg[i]==','){
			arg.push_back(tkn);
			tkn.clear();
			continue;
		}
		tkn+=cmd_arg[i];
	}

	string command=arg[0];
	
	//create file to send argument
	ofstream file;
	file.open("/data/data/com.termux/files/home/kai/lsh/tmp/commandArg.txt");
	for(int i=1;i<arg.size();i++){
		file<<arg[i]<<" ";
	}
	file.close();
	
	string output;
	string path="/data/data/com.termux/files/home/kai/lsh/cmd/"+command;
	if(fs::exists(path)){
		system((path).c_str());
	
		ifstream file2;
		file2.open("/data/data/com.termux/files/home/kai/lsh/tmp/returnArg.txt");
		string buffer2;
		while(getline(file2,buffer2)){
			output=" "+buffer2;
		}
		file2.close();
	}else{
		output="cmd404";
	}

	ofstream returnCMD;
	returnCMD.open("/data/data/com.termux/files/home/kai/lsh/tmp/returnCMD.txt");
	returnCMD<<output;
	returnCMD.close();
}
