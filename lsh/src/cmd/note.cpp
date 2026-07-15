#include<fstream>
#include<string>
#include<vector>
#include<filesystem>
#include<iostream>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;
namespace fs=std::filesystem;

void unsave(string name){

}

void write(string name,string input){
	string noteCMD;
	vector<string>content;
	cout<<BLUE<<"~/"<<name<<endl<<endl;
	while(true){
		cout<<GREEN<<"[+]:"<<YELLOW;
		getline(cin,input);
		if(input=="_save"){
			break;
		}else
		if(input=="_unsave"){
			noteCMD="unsave";
			break;
		}
		content.push_back(input);
	}
	cout<<endl;

	ofstream write;
	write.open(name);
	for(int i=0;i<content.size();i++){
		write<<content[i]<<endl;
	}
	write.close();

	if(noteCMD=="unsave"){
		fs::remove_all(name);
	}
}

int main(){
	string buffer;
	string content;
	ifstream file;
	file.open("/data/data/com.termux/files/home/kai/lsh/tmp/commandArg.txt");
	while(getline(file,buffer)){
		content=buffer;
	}
	buffer.clear();
	file.close();

	vector<string>argument;
	string tkn;
	for(int i=0;i<content.size();i++){
		if(content[i]==' '){
			argument.push_back(tkn);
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
	buffer.clear();
	parentAddress.close();

	fs::current_path(p_add);


	string noteType=argument[0];
	string name=argument[1];
	if(noteType=="write"){
		string input;
		string yn;
		if(fs::exists(name)){
			cout<<RED<<"!file_already_exist"<<endl;
			cout<<RED<<"Overwrite_file?[y/n]:";
			getline(cin,yn);
			if(yn=="N"||yn=="n"){
				return 0;
			}else
			if(yn=="Y"||yn=="y"){
				write(name,input);
			}
		}else{
			write(name,input);
		}
	}else
	if(noteType=="read"){
		cout<<BLUE<<"~/"<<name<<endl<<endl;
		int line=1;
		ifstream read;
		read.open(name);
		while(getline(read,buffer)){
			cout<<GREEN"["<<line<<"]::"<<buffer<<endl;
			line++;
		}
		cout<<endl;
		buffer.clear();
		read.close();
	}
}

