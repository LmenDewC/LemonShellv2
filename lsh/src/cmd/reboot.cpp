#include<cstdlib>
#include<fstream>
#include<iostream>
#include<filesystem>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;
namespace fs=std::filesystem;

void parent();
void drivers();
void exe();
void cmd(vector<string>name);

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
	
	vector<string> arg;
	string tkn;
	for(int i=0;i<content.size();i++){
		if(content[i]==' '){
			arg.push_back(tkn);
			tkn.clear();
			continue;
		}
		tkn+=content[i];
	}

	if(arg[0]=="parent"){
		parent();	
	}else
	if(arg[0]=="drivers"){
		drivers();
	}else
	if(arg[0]=="exe"){
		exe();
	}else
	if(arg[0]=="cmd"){
		cmd(arg);
	}else
	if(arg.empty()){
		parent();
		drivers();
		exe();
	}else{
		cout<<RED<<"!Unknown module("<<arg[0]<<")"<<endl<<endl;
	}
}

void parent(){
	int parent_status=system("g++ /data/data/com.termux/files/home/kai/lsh/src/shellv2.cpp -o /data/data/com.termux/files/home/v2");
	if(parent_status==-1){
		cout<<RED<<"!parent failed to reboot"<<endl;
		return;
	}else{
		system("g++ /data/data/com.termux/files/home/kai/lsh/src/shellv2.cpp -o /data/data/com.termux/files/home/v2");
		cout<<GREEN<<"parent rebooted"<<endl;
	}
}

void drivers(){
	int cmdDispatcher_status=system("g++ -std=c++17 /data/data/com.termux/files/home/kai/lsh/src/drivers/cmd_dispatcher.cpp -o /data/data/com.termux/files/home/kai/lsh/drivers/cmd_dispatcher");
	if(cmdDispatcher_status==-1){
		cout<<RED<<"cmd_dispatcher failed to reboot"<<endl;
	}else{
		system("g++ -std=c++17 /data/data/com.termux/files/home/kai/lsh/src/drivers/cmd_dispatcher.cpp -o /data/data/com.termux/files/home/kai/lsh/drivers/cmd_dispatcher");
		cout<<GREEN<<"cmd_dispatcher rebooted"<<endl;
	}

	int dumper_status=system("g++ -std=c++17 /data/data/com.termux/files/home/kai/lsh/src/drivers/dumper.cpp -o /data/data/com.termux/files/home/kai/lsh/drivers/dumper");
	if(dumper_status==-1){
		cout<<RED<<"dumper failed to reboot"<<endl;
	}else{
		system("g++ -std=c++17 /data/data/com.termux/files/home/kai/lsh/src/drivers/dumper.cpp -o /data/data/com.termux/files/home/kai/lsh/drivers/dumper");
		cout<<GREEN<<"dumper rebooted"<<endl;
	}
}

void exe(){
	system("/data/data/com.termux/files/home/v2");
}

void cmd(vector<string>name){
	fs::current_path("/data/data/com.termux/files/home/kai/lsh/src/cmd");
	if(fs::exists(name[1]+".cpp")){
		fs::current_path("/data/data/com.termux/files/home/kai/lsh");
		system(("g++ ./src/cmd/"+name[1]+".cpp -o ./cmd/"+name[1]).c_str());
		cout<<GREEN<<name[1]<<" command updated"<<endl<<endl;
		return;
	}else{
		cout<<RED<<"!Unknown command module("<<name[1]<<")"<<endl<<endl;
		return;
	}
}
