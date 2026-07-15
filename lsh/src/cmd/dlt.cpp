#include<fstream>
#include<string>
#include<filesystem>
#include<iostream>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;
namespace fs=std::filesystem;

int main(){
	string buffer;
	ifstream file;
	file.open("/data/data/com.termux/files/home/kai/lsh/tmp/commandArg.txt");
	string content;
	while(getline(file,buffer)){
		content=buffer;
	}
	file.close();
	buffer.clear();
	
	string target;
	string tkn;
	for(int i=0;i<content.size();i++){
		if(content[i]==' '){
			target=tkn;
			tkn.clear();
			continue;
		}
		tkn+=content[i];
	}
	
	ifstream parentAddress;
	parentAddress.open("/data/data/com.termux/files/home/kai/lsh/data/parentAddress.txt");
	string p_add;
	while(getline(parentAddress,buffer)){
		p_add=buffer;
	}
	parentAddress.close();
	buffer.clear();
	fs::current_path(p_add);
	
	if(fs::exists(target)){
		string confirmation;
		cout<<RED<<"Permanently_delete("<<target<<")?"<<endl;
		cout<<"type DELETE to continue:";
		cin>>confirmation;
		if(confirmation=="DELETE"){
			fs::remove_all(target);
			cout<<RED<<"deleted("<<target<<")"<<endl;
		}else{
			cout<<RED"aborted"<<endl;
		}
	}else{
		cout<<RED"!file/directory_404("<<target<<")"<<endl;
	}
	cout<<endl;
}
