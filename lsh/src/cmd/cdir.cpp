#include<fstream>
#include<string>
#include<vector>
#include<iostream>
#include<filesystem>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-icons.h"
using namespace std;
namespace fs=std::filesystem;

int main(){
	string buffer;
	string content;
	ifstream file;
	file.open("/data/data/com.termux/files/home/kai/lsh/tmp/commandArg.txt");
	while(getline(file,buffer)){
		content=buffer;
	}
	file.close();
	buffer.clear();

	vector<string>arg;
	string tkn;
	for(int i=0;i<content.size();i++){
		if(content[i]==' '){
			arg.push_back(tkn);
			tkn.clear();
			continue;
		}
		tkn+=content[i];
	}
	content.clear();

	string p_address;
	ifstream parentAddress;
	parentAddress.open("/data/data/com.termux/files/home/kai/lsh/data/parentAddress.txt");
	while(getline(parentAddress,buffer)){
		p_address=buffer;
	}
	fs::current_path(p_address);

	string directory=arg[0];
	if(fs::exists(directory)){
		cout<<RED<<"!("<<directory<<") already exists"<<endl<<endl;
		return 0;
	}else{
		fs::create_directory(directory);
		cout<<CYAN<<DIR<<directory<<GREEN<<" created"<<endl<<endl;
	}
}
