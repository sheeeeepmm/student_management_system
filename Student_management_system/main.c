#define _CRT_SECURE_NO_WARNINGS
#include "student.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

int main()
{
	Student* stu = NULL;//结构体指针（动态结构体数组）
	int count = 0;//当前学生人数是0
	int size = 2;//当前系统规模是两人

	//登录系统
	int login_result = login();//调用 login() 登录函数
	if (login_result == 0) {
		return 0;
	}

	//读取文件
	Read_File(&stu, &count, &size);

	int choice;

	do {
		menu();

		scanf("%d", &choice);

		switch (choice) {

		case 1:
			Show_ALL(stu, count);
			break;

		case 2:
			Add_Student(&stu, &count, &size);
			break;

		case 3:
			Del_Student(stu, &count);
			break;

		case 4:
			Modify_Student(stu, count);
			break;

		case 5:
			Search_Student(stu, count);
			break;

		case 6:
			Sort_Student(stu, count);
			break;

		case 7:
			Excellent_Student(stu, count);
			break;

		case 8:
			Fail_Student(stu, count);
			break;

		case 0:
			Save_Student(stu, count);
			printf("Thanks for using it, goodbye!\n");
			break;

		default:
			printf("Invalid input, please choose again!\n");
		}

	} while (choice != 0);
	free(stu);
	stu = NULL;

	return 0;
}