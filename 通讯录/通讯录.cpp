#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;



void showmenu()
{
	cout << "1.添加联系人" << endl;
	cout << "2.显示联系人" << endl;
	cout << "3.删除联系人" << endl;
	cout << "4.查找联系人" << endl;
	cout << "5.修改联系人" << endl;
	cout << "6.清空联系人" << endl;
	cout << "0.退出通讯录" << endl;

}
struct Person
{
	string m_name;
	string m_xingbie;
	int m_age=0;
	string m_phone;
	string m_address;
};
class Addressbook
{
	 vector<Person> personArray;
	void writeString(ofstream& out, const string& s);
	void writeInt(ofstream& out, int v);
	
	void loadAddressbook();
	void addperson();
	void delectPerson();
	void changePerson();
	void delectall();

public :
	
	void saveAddressbook();
	void showperson()const;
	int isExist(string name)const;
	void findPerson()const;
	void add()
	{
		 addperson( );
		 saveAddressbook();
	}
	void Delect()
	{
		 delectPerson( );
		 
		 saveAddressbook();
	}
	void load()
	{
		 loadAddressbook();
	}
	void change()
	{
		 changePerson( );
		 saveAddressbook();
	}
	void delect()
	{
		delectall();
		 saveAddressbook();
	}
};
const char* const kDataFile = "addressbook.dat";
void Addressbook:: writeString(ofstream& out, const string& s)
{
	uint32_t len = static_cast<uint32_t>(s.size());              // 字节长度
	out.write(reinterpret_cast<const char*>(&len), sizeof(len)); // 4 字节长度
	if (len > 0)
	{
		out.write(s.data(), static_cast<streamsize>(len));       // s.data返回值char，写s长度len个字节
	}
}
bool readString(ifstream& in, string& s)
{
	uint32_t len = 0;
	if (!in.read(reinterpret_cast<char*>(&len), sizeof(len))) return false;//读4字节存入len，if特点会先执行再判断
	s.resize(len);
	if (len > 0 && !in.read(&s[0], static_cast<streamsize>(len))) return false;
	return true;
}
void Addressbook ::writeInt(ofstream& out, int v)
{
	int32_t x = static_cast<int32_t>(v);
	out.write(reinterpret_cast<const char*>(&x), sizeof(x));
}
bool readInt(ifstream& in, int& v)
{
	int32_t x = 0;
	if (!in.read(reinterpret_cast<char*>(&x), sizeof(x))) return false;
	v = static_cast<int>(x);
	return true;
}
void Addressbook:: saveAddressbook()
{
	ofstream out(kDataFile, ios::binary | ios::trunc);
	if (!out)
	{
		cout << "文件打开失败，保存失败" << endl;
		return;
	}
	uint32_t count = static_cast<uint32_t>(personArray.size());
	out.write(reinterpret_cast<const char*>(&count), sizeof(count));
	for (size_t i = 0; i < personArray.size(); ++i)
	{
		writeString(out, personArray[i].m_name);
		writeString(out, personArray[i].m_xingbie);
		writeInt(out, personArray[i].m_age);
		writeString(out, personArray[i].m_phone);
		writeString(out, personArray[i].m_address);
	}
	out.close();
}
void Addressbook::loadAddressbook()
{
	ifstream in(kDataFile, ios::binary);
	if (!in) return;                       // 文件不存在则保持空通讯录
	uint32_t count = 0;
	if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) return;
	personArray.clear();
	for (uint32_t i = 0; i < count; ++i)
	{
		Person p;
		if (!readString(in, p.m_name)) break;
		if (!readString(in, p.m_xingbie)) break;
		if (!readInt(in, p.m_age)) break;
		if (!readString(in, p.m_phone)) break;
		if (!readString(in, p.m_address)) break;
		personArray.push_back(p);
	}
	in.close();
}
void Addressbook::addperson()
{
	Person New;
	cout << "姓名：" ;
	 cin>>New.m_name;
	cout << endl;
	string xingbie;
	cout << "性别：";
	
	while (true)
	{
		cin >> xingbie;
		if (xingbie == "男")
		{
			New.m_xingbie = xingbie;
			break;
		}
		if (xingbie == "女")
		{
			New.m_xingbie = xingbie;
			break;
		}
		cout << "请重新输入" << endl;

	}
	
	cout << endl;
	cout << "年龄:";
	cin >> New.m_age;
	cout << endl;
	cout << "电话:";
	cin >> New.m_phone ;
	cout << endl;
	cin.ignore(numeric_limits<streamsize>::max(),'\n');//读取最大长度直到换行
	cout << "地址：";
	getline (cin, New.m_address);
	cout << endl;
	personArray.push_back(New);
	system("pause");
	system("cls");

}
void Addressbook:: showperson()const
{
	if (personArray.size() == 0)
	{
		cout << "还未录入" << endl;
	}
	else
	{
		for (int i = 0;i < personArray.size();i++)
		{
			cout << "姓名：" << personArray[i].m_name << "\t";
			cout << "性别：" << personArray[i].m_xingbie << "\t";
			cout << "年龄：" <<personArray[i].m_age  << "\t";
			cout << "电话：" <<personArray[i].m_phone  << "\t";
			cout << "地址：" << personArray[i].m_address  << endl;
		}
	}
	system("pause");
	system("cls");
}
int Addressbook::isExist( string name)const
{
	for (int i = 0;i < personArray.size();i++)
	{
		if (name ==personArray[i].m_name)
		{
			return i;
			break;
		}
	}
	return -1;
}

void Addressbook::delectPerson()
{
	string name;
	cout << "请输入姓名:";
	cin >> name;
	if (isExist(name) != -1)
	{
		
		personArray.erase(personArray.begin() + isExist( name));
		
		cout << "删除成功" << endl;
		
	}
	else
	{
		cout << "查无此人" << endl;
	}
	system("pause");
	system("cls");
}
void Addressbook::findPerson()const
{
	string name;
	cout << "请输入姓名:";
	cin >> name;
	int i = isExist( name);
	if (i!= -1)
	{
		cout << "姓名：" << personArray[i].m_name << "\t";
		cout << "性别：" <<personArray[i].m_xingbie << "\t";
		cout << "年龄：" <<personArray[i].m_age << "\t";
		cout << "电话：" << personArray[i].m_phone << "\t";
		cout << "地址：" << personArray[i].m_address << endl;
	}
	else
	{
		cout << "不存在此人" << endl;
	}
	system("pause");
	system("cls");
}
void Addressbook:: changePerson()
{
	string name;
	cout << "请输入姓名:";
	cin >> name;
	int i = isExist( name);
	if (i != -1)
	{
		string xingbie;
		cout << "性别：";

		while (true)
		{
			cin >> xingbie;
			if (xingbie == "男")
			{
				personArray[isExist( name)].m_xingbie = xingbie;
				break;
			}
			if (xingbie == "女")
			{
				personArray[isExist( name)].m_xingbie = xingbie;
				break;
			}
			cout << "请重新输入" << endl;

		}

		cout << endl;
		cout << "年龄:";
		cin >> personArray[isExist( name)].m_age;
		cout << endl;

		cout << "电话:";
		cin >> personArray[isExist( name)].m_phone;
		cout << endl;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');//读取最大长度直到换行
		cout << "地址：";
		getline(cin, personArray[isExist(name)].m_address);
		cout << endl;
		
		system("pause");
		system("cls");

	}
}
void Addressbook::delectall()
{
	personArray.clear();
	personArray.shrink_to_fit();
	system("pause");
	system("cls");
}

int main()
{

	int select = 0;
	
	Addressbook abs;
	abs.load();

	
	while (true)
	{
		showmenu();
		cin >> select;
		switch (select)
		{
		case 1:abs.add();
			
			break;
		case 2:abs.showperson();
			break;
		case 3:
			abs.Delect();
			
			break;
		case 4:
			abs.findPerson();
			break;
		case 5:
			abs.change();
			break;
		case 6:
			abs.delect();
			break;
		case 0:cout << "欢迎下次使用" << endl;
			abs.saveAddressbook();
			system("pause");
			return 0;
			break;


		}
	}

	
	system("pause");

	return 0;
}