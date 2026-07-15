#include<fstream>
using namespace std;
int main(){
	//commandArg
	ofstream file;
	file.open("/data/data/com.termux/files/home/kai/lsh/tmp/commandArg.txt");
	file<<"";
	file.close();

	//returnArg
	ofstream file2;
	file2.open("/data/data/com.termux/files/home/kai/lsh/tmp/returnArg.txt");
	file2<<"";
	file2.close();

	//cmd_driver
	ofstream file3;
	file3.open("/data/data/com.termux/files/home/kai/lsh/tmp/cmd_driver.txt");
	file3<<"";
	file3.close();

	//returnCMD
	ofstream file4;
	file4.open("/data/data/com.termux/files/home/kai/lsh/tmp/returnCMD.txt");
	file4<<"";
	file4.close();

	//parentAddress
	ofstream file5;
	file5.open("/data/data/com.termux/files/home/kai/lsh/data/parentAddress.txt");
	file5<<"";
	file5.close();
}
