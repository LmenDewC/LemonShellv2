#include<iostream>
#include<unistd.h>
#include<termios.h>
using namespace std;

void nav(string key){
  if(key=="\033[A"){
    write(STDOUT_FILENO,"UP",2);
  }else
  if(key=="\033[B"){
    write(STDOUT_FILENO,"DOWN",4);
  }
}

void inputOH(){
  write(STDIN_FILENO,"\n",1);
  write(STDIN_FILENO,">>",2);  
}

void parsing(string input){
  write(STD_FILENO,"\n",1);
  write(STD_FILENO,input.data(),input.size());
}

int main(){
  termios oldSetting,newSetting;
  tcgetattr(STDIN_FILENO,TCSANOW,&oldsSetting);
  newSetting=oldSetting;
  newSetting.c_lflag &=~(ICANON|ECHO  );
  tcsetattr(STDIN_FILENO,TCSANOW,&newSetting);
  write(STDIN_FILENO,">>",2);
  char buffer[3];
  int bytes;
  string input;
  while(true){
    bytes=read(STDIN_FILENO,buffer,1);
    if(buffer[0]=='\033'){
      string key(buffer,bytes);
      nav(key);
      inputOH();
      key.clear();
      continue;
    }else
    if(buffer[0]=='\n'){
       parsing(input);
      inputOH();
      input.clear()
      continue;
    }
    input+=buffer;
    write(STDIN_FILENO,buffer,bytes);
  }
