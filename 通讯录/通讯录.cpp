// 通讯录.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include<iostream>
#include<vector>
#include<string>
#define Max 1000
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
	int m_age;
	string m_phone;
	string m_address;
};
struct Addressbook
{
	struct vector<Person> personArray;
	
};
void addperson(Addressbook &abs)
{
	Person New;
	cout << "姓名：" ;
	cin >> New.m_name;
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
	cout << "地址：";
	cin >> New.m_address;
	cout << endl;
	abs.personArray.push_back(New);
	system("pause");
	system("cls");

}
void showperson(Addressbook&abs)
{
	if (abs.personArray.size() == 0)
	{
		cout << "还未录入" << endl;
	}
	else
	{
		for (int i = 0;i < abs.personArray.size();i++)
		{
			cout << "姓名：" << abs.personArray[i].m_name  << "\t";
			cout << "性别：" << abs.personArray[i].m_xingbie << "\t";
			cout << "年龄：" << abs.personArray[i].m_age  << "\t";
			cout << "电话：" << abs.personArray[i].m_phone  << "\t";
			cout << "地址：" << abs.personArray[i].m_address  << endl;
		}
	}
	system("pause");
	system("cls");
}
int isExist(Addressbook& abs, string name)
{
	for (int i = 0;i < abs.personArray.size();i++)
	{
		if (name == abs.personArray[i].m_name)
		{
			return i;
			break;
		}
	}
	return -1;
}

void delectPerson(Addressbook& abs)
{
	string name;
	cout << "请输入姓名:";
	cin >> name;
	if (isExist(abs,name) != -1)
	{
		
		abs.personArray.erase(abs.personArray.begin() + isExist(abs, name));
		
		cout << "删除成功" << endl;
		
	}
	else
	{
		cout << "查无此人" << endl;
	}
	system("pause");
	system("cls");
}
void findPerson(Addressbook&abs)
{
	string name;
	cout << "请输入姓名:";
	cin >> name;
	int i = isExist(abs, name);
	if (i!= -1)
	{
		cout << "姓名：" << abs.personArray[i].m_name << "\t";
		cout << "性别：" << abs.personArray[i].m_xingbie << "\t";
		cout << "年龄：" << abs.personArray[i].m_age << "\t";
		cout << "电话：" << abs.personArray[i].m_phone << "\t";
		cout << "地址：" << abs.personArray[i].m_address << endl;
	}
	else
	{
		cout << "不存在此人" << endl;
	}
	system("pause");
	system("cls");
}
void changePerson(Addressbook& abs)
{
	string name;
	cout << "请输入姓名:";
	cin >> name;
	int i = isExist(abs, name);
	if (i != -1)
	{
		string xingbie;
		cout << "性别：";

		while (true)
		{
			cin >> xingbie;
			if (xingbie == "男")
			{
				abs.personArray[isExist(abs, name)].m_xingbie = xingbie;
				break;
			}
			if (xingbie == "女")
			{
				abs.personArray[isExist(abs, name)].m_xingbie = xingbie;
				break;
			}
			cout << "请重新输入" << endl;

		}

		cout << endl;
		cout << "年龄:";
		cin >> abs.personArray[isExist(abs, name)].m_age;
		cout << endl;
		cout << "电话:";
		cin >> abs.personArray[isExist(abs, name)].m_phone;
		cout << endl;
		cout << "地址：";
		cin >> abs.personArray[isExist(abs, name)].m_address;
		cout << endl;
		
		system("pause");
		system("cls");

	}
}
void delectall(Addressbook &abs)
{
	abs.personArray.clear();
	abs.personArray.shrink_to_fit();
	system("pause");
	system("cls");
}


int main()
{

	int select = 0;
	
	Addressbook abs;
	
	while (true)
	{
		showmenu();
		cin >> select;
		switch (select)
		{
		case 1:addperson(abs);
			break;
		case 2:showperson(abs);
			break;
		case 3:
			delectPerson(abs);
			break;
		case 4:
			findPerson(abs);
			break;
		case 5:
			changePerson(abs);
			break;
		case 6:
			delectall(abs);
			break;
		case 0:cout << "欢迎下次使用" << endl;
			system("pause");
			return 0;
			break;


		}
	}
	system("pause");
	return 0;
}