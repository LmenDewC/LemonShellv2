#include<iostream>
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
using namespace std;

int main(){
	cout<<RESET;
	cout<<"arg[0]::"<<GREEN<<"config"<<endl<<RESET;
	cout<<"arg[1]::"<<GREEN<<"options || <options>"<<endl<<RESET;
	cout<<"arg[2]::"<<GREEN<<"true || false"<<endl<<RESET;
	cout<<"format@option::"<<YELLOW<<"config options"<<endl<<RESET;
	cout<<"format@<options>::"<<YELLOW<<"config <options> true || false"<<endl<<endl;
}
