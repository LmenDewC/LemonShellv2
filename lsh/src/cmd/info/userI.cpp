#include<iostream>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;

int main(){
	cout<<RESET;
	cout<<"arg[0]::"<<GREEN<<"user"<<endl<<RESET;
	cout<<"arg[1]::"<<GREEN<<"<username>"<<endl<<RESET;
	cout<<"format::"<<YELLOW<<"user <username>"<<endl;
	cout<<RED<<"note:you can only sign up using arg[0]::adduser"<<endl<<endl;
}
