#include<fstream>
#include<string>
#include<cstdlib>
#include<filesystem>

using namespace std;
namespace fs=std::filesystem;

int main(){
	string buffer;
	string content;
	ifstream file;
	file.open("/data/data/com.termux/files/home/kai/lsh/tmp/commandArg.txt");
	while(getline(file,buffer)){
		content="./"+buffer;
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

	string p_add;
	ifstream parentAddress;
	parentAddress.open("/data/data/com.termux/files/home/kai/lsh/data/parentAddress.txt");
	while(getline(parentAddress,buffer)){
		p_add=buffer;
	}
	fs::current_path(p_add);

	system((target).c_str());
}
