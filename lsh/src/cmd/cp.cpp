#include<fstream>
#include<string>
#include<filesystem>
#include<iostream>
#include<vector>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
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
	parentAddress.close();
	buffer.clear();

	fs::current_path(p_address);

	string target=arg[0];
	string destination=arg[1];
	if(fs::exists(target)){
		try{
			fs::copy(target,destination);
		}
		catch(const fs::filesystem_error& e){
			cout<<RED<<"!"<<e.what()<<endl<<endl;
			return 0;
		}
	}else{
		cout<<RED<<"!"<<target<<" does not exist"<<endl<<endl;
		return 0;
	}


}
