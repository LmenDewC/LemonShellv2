#include<iostream>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;

int main(){
	cout<<RESET;
	cout<<"arg[0]::"<<GREEN<<"note"<<endl<<RESET;
	cout<<"arg[1]::"<<GREEN<<"write || read"<<endl<<RESET;
	cout<<"arg[2]::"<<GREEN<<"<fileName>"<<endl<<RESET;
	cout<<"format@write::"<<YELLOW<<"note write <fileName>"<<endl<<RESET;
	cout<<"format@read::"<<YELLOW<<"note read <fileName>"<<endl<<YELLOW;
	cout<<"Inbuilt_cmds:"<<endl;
	cout<<GREEN<<"[+]::"<<YELLOW<<"<input>"<<endl;
	cout<<"[+]::"<<YELLOW<<"_save || _unsave"<<endl<<endl;
}
