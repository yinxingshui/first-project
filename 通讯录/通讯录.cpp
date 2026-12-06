// 通讯录.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include<iostream>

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
	struct Person personArray[Max];
	int  m_size;
};
void addperson(Addressbook *abs)
{
	string name;
	cout << "姓名：" ;
	cin >> name;
	abs->personArray[abs->m_size].m_name=name;
	cout << endl;
	string xingbie;
	cout << "性别：";
	
	while (true)
	{
		cin >> xingbie;
		if (xingbie == "男")
		{
			abs->personArray[abs->m_size].m_xingbie = xingbie;
			break;
		}
		if (xingbie == "女")
		{
			abs->personArray[abs->m_size].m_xingbie = xingbie;
			break;
		}
		cout << "请重新输入" << endl;

	}
	
	cout << endl;
	int age;
	cout << "年龄:";
	cin >> age;
	abs->personArray[abs->m_size].m_age = age;
	cout << endl;
	string phone;
	cout << "电话:";
	cin >> phone;
	abs->personArray[abs->m_size].m_phone = phone;
	cout << endl;
	string address;
	cout << "地址：";
	cin >> address;
	abs->personArray[abs->m_size].m_address = address;
	cout << endl;
	abs->m_size++;
	system("pause");
	system("cls");

}
void showperson(Addressbook* abs)
{
	if (abs->m_size == 0)
	{
		cout << "还未录入" << endl;
	}
	else
	{
		for (int i = 0;i < abs->m_size;i++)
		{
			cout << "姓名：" << abs->personArray[i].m_name  << "\t";
			cout << "性别：" << abs->personArray[i].m_xingbie << "\t";
			cout << "年龄：" << abs->personArray[i].m_age  << "\t";
			cout << "电话：" << abs->personArray[i].m_phone  << "\t";
			cout << "地址：" << abs->personArray[i].m_address  << endl;
		}
	}
	system("pause");
	system("cls");
}
int isExist(Addressbook* abs, string name)
{
	for (int i = 0;i < abs->m_size;i++)
	{
		if (name == abs->personArray[i].m_name)
		{
			return i;
			break;
		}
	}
	return -1;
}

void delectPerson(Addressbook* abs)
{
	string name;
	cout << "请输入姓名:";
	cin >> name;
	if (isExist(abs,name) != -1)
	{
		for (int i = isExist(abs, name);i < abs->m_size;i++)
		{
			abs->personArray[i] = abs->personArray[i + 1];
		}
		cout << "删除成功" << endl;
		abs->m_size--;
	}
	else
	{
		cout << "查无此人" << endl;
	}
	system("pause");
	system("cls");
}
void findPerson(Addressbook *abs)
{
	string name;
	cout << "请输入姓名:";
	cin >> name;
	int i = isExist(abs, name);
	if (i!= -1)
	{
		cout << "姓名：" << abs->personArray[i].m_name << "\t";
		cout << "性别：" << abs->personArray[i].m_xingbie << "\t";
		cout << "年龄：" << abs->personArray[i].m_age << "\t";
		cout << "电话：" << abs->personArray[i].m_phone << "\t";
		cout << "地址：" << abs->personArray[i].m_address << endl;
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
	int i = isExist(&abs, name);
	if (i != -1)
	{
		string xingbie;
		cout << "性别：";

		while (true)
		{
			cin >> xingbie;
			if (xingbie == "男")
			{
				abs.personArray[i].m_xingbie = xingbie;
				break;
			}
			if (xingbie == "女")
			{
				abs.personArray[i].m_xingbie = xingbie;
				break;
			}
			cout << "请重新输入" << endl;

		}

		cout << endl;
		int age;
		cout << "年龄:";
		cin >> age;
		abs.personArray[i].m_age = age;
		cout << endl;
		string phone;
		cout << "电话:";
		cin >> phone;
		abs.personArray[i].m_phone = phone;
		cout << endl;
		string address;
		cout << "地址：";
		cin >> address;
		abs.personArray[i].m_address = address;
		cout << endl;

		system("pause");
		system("cls");

	}
}


int main()
{

	int select = 0;
	
	Addressbook abs;
	abs.m_size = 0;
	while (true)
	{
		showmenu();
		cin >> select;
		switch (select)
		{
		case 1:addperson(&abs);
			break;
		case 2:showperson(&abs);
			break;
		case 3:
			delectPerson(&abs);
			break;
		case 4:
			findPerson(&abs);
			break;
		case 5:
			changePerson(abs);
			break;
		case 6:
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