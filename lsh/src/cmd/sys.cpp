#include<fstream>
#include<string>
#include<vector>
#include<cstdlib>
#include<iostream>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;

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
	for(int i=0;i<content[i];i++){
		if(content[i]==' '){
			arg.push_back(tkn);
			tkn.clear();
			continue;
		}
		tkn+=content[i];
	}
	content.clear();
	
	string sysArg;
	for(int i=0;i<arg.size();i++){
		sysArg+=arg[i]+' ';
	}
	try{
		system((sysArg).c_str());
	}catch(const system_error& e){
		cout<<RED<<"!"<<e.what()<<endl<<endl;
		return 0;
	}
}
