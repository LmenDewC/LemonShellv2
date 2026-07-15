#include<iostream>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;

int main(){
	cout<<RESET;
	cout<<"arg[0]::"<<GREEN<<"ls"<<endl<<RESET;
	cout<<"arg[1]::"<<GREEN<<"<path> || dir || files"<<endl<<RESET;
	cout<<"arg[2]::"<<GREEN<<"<path>"<<endl<<RESET;
	cout<<"format@<path>::"<<YELLOW<<"ls <path>"<<endl<<RESET;
	cout<<"format@dir::"<<YELLOW<<"ls dir <path>"<<endl<<RESET;
	cout<<"format@files::"<<YELLOW<<"ls files <path>"<<endl<<endl;
}
