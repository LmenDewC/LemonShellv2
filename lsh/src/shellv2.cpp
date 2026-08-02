#include"/data/data/com.termux/files/home/kai/lsh/lib/core.h"
#include"/data/data/com.termux/files/home/kai/lsh/lib/font-color.h"
#include"/data/data/com.termux/files/home/kai/lsh/lib/pathRoute.h"

string currentuser="guest";
string process="lsh";

string icon="true";
string terminal_info="true";

void userIcon(){
	string user="/data/data/com.termux/files/home/kai/lsh/data/userGUI/"+currentuser+".txt";
	if(!fs::exists(user)){
		return;
	}
	string buffer;
	ifstream iconFile;
	iconFile.open(user);
	while(getline(iconFile,buffer)){
		cout<<GREEN<<buffer<<endl;
	}
	iconFile.close();
	buffer.clear();
	cout<<endl;
}

void termInfo(){
	string dir=fs::current_path();
	cout
	<<CYAN<<currentuser
	<<GREEN<<"@"
	<<YELLOW<<process
	<<BLUE<<"~"<<dir
	<<RESET<<endl;
}

void display(){
	if(icon=="true"){
		userIcon();
		
	}
	if(terminal_info=="true"){
		termInfo();
	}
}

void parentAddress(){
	string address=fs::current_path();
	ofstream parentAddress;
	parentAddress.open("/data/data/com.termux/files/home/kai/lsh/data/parentAddress.txt");
	parentAddress<<address;
	parentAddress.close();
}

void sd(vector<string>arg);
void clear(vector<string>arg);
void user(vector<string>arg);
void adduser(vector<string>arg);
void whoami(vector<string>arg);
void help(vector<string>arg);
void config(vector<string>arg);

int main(){

	map<string,function<void(vector<string>)>>commandList={
		{"sd",sd},
		{"clear",clear},
		{"user",user},
		{"adduser",adduser},
		{"whoami",whoami},
		{"help",help},
		{"config",config}
	};

	string input;
	
	vector<string>bffr;
	clear(bffr);
	
	userIcon();
	termInfo();
	while(true){
	parentAddress();
	
	cout<<YELLOW">>";
	getline(cin,input);
	
	//debugging safety protocol
	if(input=="close"){
		break;
	}else
	if(input!=""){

	vector<string>input_PUSH;
	vector<string>input_SEGM;
	string tkn;
	
	for(char c:input){
		if(c==' '){
			if(!tkn.empty()){
				input_SEGM.push_back(tkn);
				tkn.clear();
			}
			continue;
		}
		tkn+=c;
	}
	if(!tkn.empty()){
		input_SEGM.push_back(tkn);
		tkn.clear();
	}
	input_PUSH=input_SEGM;
	input_SEGM.clear();


	//command handler
	ofstream cmd_driver;
	cmd_driver.open("/data/data/com.termux/files/home/kai/lsh/tmp/cmd_driver.txt");
	for(int i=0;i<input_PUSH.size();i++){
		cmd_driver<<input_PUSH[i]<<',';
	}
	cmd_driver.close();

	system("/data/data/com.termux/files/home/kai/lsh/drivers/cmd_dispatcher");

	ifstream returnCMD;
	returnCMD.open("/data/data/com.termux/files/home/kai/lsh/tmp/returnCMD.txt");
	string content;
	string buffer;
	while(getline(returnCMD,content)){
		buffer=content;
	}
	returnCMD.close();
	vector<string>argumentReturn;
	argumentReturn.push_back(buffer);
	
	string command;
	string input_buffer=input_PUSH[0];
	for(int i=0;i<input_buffer.size();i++){
		if(input_buffer[i]==' '){
			command=tkn;
			continue;
		}
		tkn+=input_buffer[i];
	}

	//output handling
	if(!buffer.empty()&&buffer!="cmd404"){
		for(int i=0;i<argumentReturn.size();i++){
                	cout<<argumentReturn[i];
		}
		cout<<RESET<<endl;
	}else
	if(buffer=="cmd404"){
		if(commandList.find(input_PUSH[0])!=commandList.end()){
			commandList[input_PUSH[0]](input_PUSH);
			display();
		}else{
			string argument;
			for(int i=0;i<input_PUSH.size();i++){
				argument+=input_PUSH[i]+' ';
			}
			cout<<GREEN;
			system((argument).c_str());
		}
	}
	//log handling
	system("/data/data/com.termux/files/home/kai/lsh/drivers/dumper");
	}
	//end of while loop
	}
}

void sd(vector<string>arg){
	string directory=arg[1];
	if(fs::exists(directory)){
		fs::current_path(directory);
	}else
	if(directory=="~"){
		fs::current_path("/data/data/com.termux/files/home/");
	}else{
		cout<<RED"!err404("<<directory<<")"<<RESET<<endl;
	}
}

void clear(vector<string>arg){
	system("clear");
}

void user(vector<string>arg){
	string name=arg[1];
	vector<string>bffr;
	if(name=="guest"&&currentuser!=name){
		currentuser=name;
		clear(bffr);
		return;
	}else
	if(currentuser==name){
		cout<<RED<<"You're already "<<CYAN<<name<<endl<<endl;
		return;
	}
	string password;

	string buffer;
	string content;

	ifstream users;
	users.open("/data/data/com.termux/files/home/kai/lsh/data/users.txt");
	while(getline(users,buffer)){
		content=buffer;
	}
	users.close();
	buffer.clear();

	vector<string>userList;
	string tkn;
	for(int i=0;i<content.size();i++){
		if(content[i]==','){
			userList.push_back(tkn);
			tkn.clear();
			continue;
		}
		tkn+=content[i];
	}
	content.clear();

	ifstream userPass;
	userPass.open("/data/data/com.termux/files/home/kai/lsh/data/userPass.txt");
	while(getline(userPass,buffer)){
		content=buffer;
	}
	userPass.close();
	buffer.clear();

	vector<string>passList;
	for(int i=0;i<content.size();i++){
		if(content[i]==','){
			passList.push_back(tkn);
			tkn.clear();
			continue;
		}
		tkn+=content[i];
	}
	content.clear();
	
	int index=-1;
	bool  user_confirm=false;
	for(int i=0;i<userList.size();i++){
		if(userList[i]==name){
			index=i;
			user_confirm=true;
			cout<<GREEN<<"password: "<<BLACK;
			getline(cin,password);
			cout<<RESET;
			break;
		}
	}
	if(user_confirm==true){
		if(passList[index]==password){
			currentuser=name;
			clear(bffr);
		}else{
			cout<<RED<<"!Access Denied"<<endl<<endl;
			return;
		}
	}else{
		cout<<RED<<"who's "<<name<<"?"<<endl<<endl;
		return;
	}
}

void adduser(vector<string>arg){
	if(currentuser=="kai"){
		string name=arg[1];
		string password;

		string buffer;
		string content;
		ifstream users;
		users.open("/data/data/com.termux/files/home/kai/lsh/data/users.txt");
		while(getline(users,buffer)){
			content=buffer;
		}
		users.close();
		buffer.clear();

		vector<string>userList;
		string tkn;
		for(int i=0;i<content.size();i++){
			if(content[i]==','){
				userList.push_back(tkn);
				tkn.clear();
				continue;
			}
			tkn+=content[i];
		}
		content.clear();

		ifstream userPass;
		userPass.open("/data/data/com.termux/files/home/kai/lsh/data/userPass.txt");
		while(getline(userPass,buffer)){
			content=buffer;
		}
		userPass.close();
		buffer.clear();
		
		vector<string>passList;
		for(int i=0;i<content.size();i++){
			if(content[i]==','){
				passList.push_back(tkn);
				tkn.clear();
				continue;
			}
			tkn+=content[i];
		}
		content.clear();
		int index=-1;
		string yn;	
		bool reset=false;
		bool user_confirm=false;
		for(int i=0;i<userList.size();i++){
			if(userList[i]==name){
				cout<<RED"!User already exist"<<endl;
				cout<<"Reset password? [y/n]: "<<RESET;
				getline(cin,yn);
				if(yn=="y"||yn=="Y"){
					reset=true;
					index=i;
					break;
				}else{
					return;
				}
				
			}
			if(i==userList.size()-1){
				cout<<GREEN<<"password: ";
				getline(cin,password);
				user_confirm=true;
			}
		}

		if(reset==true){
			cout<<GREEN<<"Old password: ";
			getline(cin,password);
			if(password==passList[index]){
				password.clear();
				cout<<GREEN<<"New password: ";
				getline(cin,password);
				passList[index]=password;
				ofstream resetPass;
				resetPass.open("/data/data/com.termux/files/home/kai/lsh/data/userPass.txt");
				for(int i=0;i<passList.size();i++){
					resetPass<<passList[i]<<',';
				}
				resetPass.close();
				return;
			}else{
				cout<<RED<<"!Incorrect password"<<endl<<endl;
				return;
			}
			return;
		}

		if(user_confirm==true){
			ofstream adduser;
			adduser.open("/data/data/com.termux/files/home/kai/lsh/data/users.txt");
			for(int i=0;i<userList.size();i++){
				adduser<<userList[i]<<',';
			}
			adduser<<name<<','<<endl;
			adduser.close();

			ofstream addpass;
			addpass.open("/data/data/com.termux/files/home/kai/lsh/data/userPass.txt");
			for(int i=0;i<passList.size();i++){
				addpass<<passList[i]<<',';
			}
			addpass<<password<<',';
			addpass.close();
		}
	}
}

void whoami(vector<string>arg){
	cout<<GREEN<<"I am "<<CYAN<<currentuser<<endl;
}

void help(vector<string>arg){
	string path_rewind=fs::current_path();
	string commandListing;
	bool confirm;
	if(arg.size()==1){
		fs::current_path("/data/data/com.termux/files/home/kai/lsh/cmd/info");
		for(const auto& commands:fs::directory_iterator(".")){
			if(commands.is_regular_file()){
				commandListing=commands.path().filename().string();
				cout<<GREEN<<commandListing<<", ";
			}else
			if(fs::current_path().empty()){
				cout<<RED<<"!No command modules available"<<endl;
				cout<<"Create Modules @"<<BLUE<<fs::current_path()<<endl;
			}
		}
	}else
	if(arg.size()==2){
		string commandType=arg[1];
		fs::current_path("/data/data/com.termux/files/home/kai/lsh/cmd/info");
		if(fs::exists(commandType)){
			system(("./"+commandType).c_str());
		}else{
			cout<<RED<<"!Unknown command("<<commandType<<")"<<endl<<endl;
		}
	}
	cout<<endl;
	fs::current_path(path_rewind);
}

void config(vector<string>arg){

	if(arg.size()==1){
		cout<<RESET<<"userIcon=";
		if(icon=="true"){
			cout<<GREEN;
		}else{
			cout<<RED;
		}
		cout<<icon<<endl;
		cout<<RESET<<"termInfo=";
		if(terminal_info=="true"){
			cout<<GREEN;
		}else{
			cout<<RED;
		}
		cout<<terminal_info<<endl;
		return;
	}
	string which=arg[1];
	string biswitch=arg[2];

	if(which=="termInfo"){
		if(biswitch=="true"||biswitch=="false"){
			terminal_info=biswitch;
			return;
		}
	}else
	if(which=="userIcon"){
		if(biswitch=="true"||biswitch=="false"){
			icon=biswitch;
			return;
		}
	}else{
		cout<<RED<<"Unknown configuration("<<which<<")"<<endl;
		return;
	}
	cout<<RED<<"!Invalid switch"<<endl<<endl;
}
