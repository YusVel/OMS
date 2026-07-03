#include <iostream>
#include <fstream>
#include <string>
#include <istream>
#include <ostream>
#include <vector>
#include <locale>
#include <windows.h>
#define FILENAME "tarif2.txt"
using std:: cout;
using std::cin;
using std::endl;
using std::string;
using std::vector;
using std::getline;
using std::fstream;
using std::ifstream;
using std::ofstream;
using std::istream;
using std::ostream;

class CodeOMS
{
	string code;
	double COSTadult{ 0 };
public:
	CodeOMS(){};
	CodeOMS(string code) :code(code) {};
	string& getCodeName() { return code; }
	double getCOST() { return COSTadult; }
	void setCOST(double cost) { this->COSTadult = cost; }
	CodeOMS& operator=(const CodeOMS& another)
	{
		this->code = another.code;
		this->COSTadult = another.COSTadult;
		return *this;
	}
	friend istream& operator>>(istream& in,  CodeOMS& CODE)
	{
		CodeOMS tmp;
		if (!getline(in, tmp.code, '\t')) {
			in.ignore();
		}
		
		in >> tmp.COSTadult;
		in.ignore(1000,'\n');
		CODE = tmp;
		return in;
	}
	friend ostream& operator<<(ostream& out, const CodeOMS& CODE)
	{
		out << CODE.code << '\t'
			<< CODE.COSTadult << '\t';
		return out;
	}
};
void makeReadadble(string& line)
{
	for (int i = 1; i < line.size() - 1&&line.size()!=0; i++)
	{
		if (line[i - 1] >= 48 && line[i - 1] <= 57 && line[i] == ',' && line[i + 1] >= 48 && line[i + 1] <= 57)
		{
			line[i] = '.';
		}
	}
	line += '\n';
}

void prepareFileToRead(string name)
{
	fstream file(name);
	fstream file2("Readable_"+name);
	vector<string> arrayLines(300);
	string tmp;
	if (file.is_open())
	{
		while (!file.eof())
		{
			getline(file, tmp);
			makeReadadble(tmp);
			arrayLines.emplace_back(tmp);
			if (file.eof()) { break; }
		}
	}
	else
	{
		cout << "\n*******************\nprepareFileToRead:\nFILE in NOT opened!\n*******************\n";
	}
	file.close();

	if (file2.is_open())
	{
		for (int i = 0; i < arrayLines.size(); i++)
		{
			file2 << arrayLines[i];
		}
	}
	else
	{
		cout << "\n*******************\nprepareFileToRead:\nFILE 2 in NOT opened!\n*******************\n";
	}
	
	file2.close();
}

vector<CodeOMS> makeData(string filename)
{
	fstream file;
	vector<CodeOMS> data;
	file.open(filename);
	if (file.is_open())
	{
		while (!file.eof())
		{
			CodeOMS tmp;
			if (!(file >> tmp)) { break; }
			data.emplace_back(tmp);
		}
	}
	else
	{
		cout << "\n*******************\nFILE in NOT opened!\n*******************\n";
	}

	file.close();
	return data;
}

int main()
{
	string filename = FILENAME;
	setlocale(LC_ALL, "rus");
	prepareFileToRead(filename);
	vector<CodeOMS> data = makeData("Readable_" + filename); 




	
	SetConsoleCP(1251);  
	SetConsoleOutputCP(1251);
	while (true)
	{
		//test
		ofstream outfile("test.txt", std::ios::trunc);
		if (!outfile.is_open())
		{
			cout << "test.txt НЕ ОТКРЫЛСЯ!!!\n";
		}
		///////end test
		vector<CodeOMS> input;
		string tmp;
		cout << "Enter codes OMS ( q ended!): ";

		while (cin >> tmp)
		{
			if (tmp == "q") { break; }
			CodeOMS t(tmp);
			input.emplace_back(t);
		}
		cout << endl << "*********************************\n";
		double sum = 0;
		for (int i = 0; i < input.size(); i++)
		{
			for (int j = 0; j < data.size(); j++)
			{
				if (input[i].getCodeName() == data[j].getCodeName())
				{
					sum += data[j].getCOST();
					cout << data[j].getCodeName() << "\t" << data[j].getCOST() << endl;;
				}
			}
		}
		for (int i = 0; i < input.size(); i++)
		{
			outfile << input[i].getCodeName() << " ";
		}
		outfile << "\t\tSUMMA: " << sum << '\n';
		cout << "\t\tSUMMA: " << sum << endl << "************test.txt has written*************\n";
		outfile.close();
	}
	return 0;
}
