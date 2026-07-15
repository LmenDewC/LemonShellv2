#include<fstream>
#include<string>
#include<filesystem>
#include<iostream>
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
	
	string p_add;
	ifstream parentAddress;
	parentAddress.open("/data/data/com.termux/files/home/kai/lsh/data/parentAddress.txt");
	while(getline(parentAddress,buffer)){
		p_add=buffer;
	}
	parentAddress.close();
	buffer.clear();
	fs::current_path(p_add);
	
	string list;
	if(arg[0]=="files"){
		cout<<endl;
		for(const auto& listing:fs::directory_iterator(arg[1])){
			if(listing.is_regular_file()){
				list=listing.path().filename().string();
				cout<<GREEN<<FILE<<list<<endl;
			}
		}
		cout<<endl;
	}else
	if(arg[0]=="dir"){
		cout<<endl;
		for(const auto& listing:fs::directory_iterator(arg[1])){
			if(listing.is_directory()){
				list=listing.path().filename().string();
				cout<<CYAN<<DIR<<list<<endl;
			}
		}
		cout<<endl;
	}else
	if(arg.size()==1){
		cout<<endl;
		for(const auto& listing:fs::directory_iterator(arg[0])){
			if(listing.is_regular_file()){
				list=listing.path().filename().string();
				cout<<GREEN<<FILE<<list<<endl;
			}else
			if(listing.is_directory()){
				list=listing.path().filename().string();
				cout<<CYAN<<DIR<<list<<endl;
			}
		}
		cout<<endl;
	}else
	if(!arg.empty()){
		cout<<"ehhh"<<endl;
		for(const auto& listing:fs::directory_iterator(".")){
			if(listing.is_regular_file()){
				list=listing.path().filename().string();
				cout<<GREEN<<FILE<<list<<endl;
			}else
			if(listing.is_directory()){
				list=listing.path().filename().string();
				cout<<CYAN<<DIR<<list<<endl;
			}
		}
		cout<<endl;
	}
}
