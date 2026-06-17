#define _CRT_SECURE_NO_WARNINGS
#include "student.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>


//登录函数
int login()
{
	char pwd[20];
	
	for (int step = 1; step <= 3; step++) {
		printf("Please enter your password!^v^\n");
		scanf("%s", pwd);
		if (strcmp(pwd, PWD) == 0) {//比较输入字符串和密码是否一致
			printf("Login successful!\n");
			return 1;//成功返回值为1
		}
		else {
			printf("Wrong password, please try again!\n" );
		}
	}
	printf("The password was entered incorrectly three times in a row, please try again later!\n");
	return 0;//错误返回值为0

}




//学号是唯一标识符，根据学号增删改查学生信息
int Find_id(Student* stu, int count, char id[])
{
	for (int i = 0; i < count; i++) {
		if (strcmp(stu[i].id, id) == 0) {
			return i;//返回这个学生在数组里的位置
		}
	}
	return -1;//遍历结束没有找到，返回-1

}




//判断闰年

int Orleap(int year)
{
	if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0) {
		return 1;
	}
	return 0;
}


//检查日期是否合法
int Check_date(int year, int month, int day)
{
	int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	if (Orleap(year)) {
		days[1] = 29;
	}

	if (month < 1 || month>12) {
		return 0;
	}

	if (day<1 || day>days[month - 1]) {
		return 0;
	}

	if (year > 2026) {
		return 0;
	}

	if (year < 1926) {
		return 0;
	}
	return 1;
}







//读取文件（判断文件是否为初始状态，然后动态分配数组stu大小）
void Read_File(Student** stu, int* count, int* size)//二级结构体指针给stu分配内存，整形指针count修改学生人数 size修改数组容量
{
	FILE* fp = fopen("student.txt", "r");

	/*             文件初始状态（未存入过信息）             */
	if (fp == NULL) {
		*stu = (Student*)malloc(sizeof(Student) * (*size));
		*count = 0;
		return 0;

	}

	/*        已存入过信息（重新分配数组保存信息）          */
	//先将*stu *count  *size初始化
	*count = 0;
	*size = 2;

	*stu = (Student*)malloc(sizeof(Student) * (*size));

	if (*stu == NULL)
	{
		printf("malloc error\n");
		return;
	}

	while (
		fscanf(fp, "%s %s %s %d %d %d %lf",
			(*stu)[*count].id,
			(*stu)[*count].name,
			(*stu)[*count].sex,
			&(*stu)[*count].year,
			&(*stu)[*count].month,
			&(*stu)[*count].day,
			&(*stu)[*count].score) == 7){
		(*count)++;//读取到有效数据，人数就增加

		if (*count >= *size) {
			*size = (*size) * 2;

			Student* Stu = (Student*)realloc(*stu, sizeof(Student) * (*size));

			if (Stu == NULL)//realloc内存分配失败会返回空指针NULL，所以定义一个新指针接收数据
			{
				printf("realloc error\n");
				fclose(fp);
				return;
			}

			*stu = Stu;
		}
	}
	fclose(fp);
}







//系统菜单
void menu()
{
	printf("\n");
	printf("**********************************************************************************************\n");
	printf("                       Student Information Management System                                  \n");
	printf("**********************************************************************************************\n");
	printf("                    Please choose the service you want to check                               \n");
	printf("**********************************************************************************************\n");
	printf("			1. Show all student information                                                   \n");
	printf("			2. Add student information                                                        \n");
	printf("			3. Delete student information                                                     \n");
	printf("			4. Modify Student Information                                                     \n");
	printf("			5. Search student information                                                     \n");
	printf("			6. Grade Ranking                                                                  \n");
	printf("			7. Filter out students with grades above 90                                       \n");
	printf("			8. Filter out students who scored below 60                                        \n");
	printf("==============================================================================================\n");
	printf("			0. Exit System                                                                    \n");

	printf("==============================================================================================\n");

}



//显示学生全部信息

void Show_ALL(Student* stu, int count)
{
	if (count == 0) {
		printf("No student information available!\n");
		return;

	}

	printf("=================================================================================================================\n");
	printf(" ID		     Name		  Gender		 	Date of Birth		  Score\n");
	printf("=================================================================================================================\n");

	for (int i = 0; i < count; i++) {
		printf(" %s	       %s		   %s	    	          %d %d %d		      %lf\n", 
			stu[i].id, 
			stu[i].name, 
			stu[i].sex, 
			stu[i].year, 
			stu[i].month,
			stu[i].day, 
			stu[i].score);
	
	}
	printf("=================================================================================================================\n");
}



//增加学生信息
void Add_Student(Student** stu, int* count, int* size)
{
	Student temp1;
	printf("Please enter your student ID:\n");
	scanf("%s", temp1.id);
	if (Find_id(*stu, *count, temp1.id) != -1) {//调用查找学号，比较是否存在相同学号
		printf("This student ID already exists!\n");
		return;
	}

	printf("Please enter your name:\n");
	scanf("%s", temp1.name);


	while (1) {
		printf("Please enter your gender (F or Female  / M or Male ):\n");
		scanf("%s", temp1.sex);
		if (strcmp(temp1.sex, "F") == 0 || strcmp(temp1.sex, "M") == 0 || 
			strcmp(temp1.sex, "Female") == 0 || strcmp(temp1.sex, "Male") == 0 ||
			strcmp(temp1.sex, "female") == 0 || strcmp(temp1.sex, "male") == 0) {
			break;
		}
		printf("Wrong gender input, please enter again!\n");
	}


	while (1) {
		printf("Please enter your date of birth (YYYY MM DD):\n");
		scanf("%d%d%d", &temp1.year, &temp1.month, &temp1.day);

		if (Check_date(temp1.year, temp1.month, temp1.day)) {
			break;
		}
		printf("Invalid date, please enter it again!\n");
	
	}

	printf("Please enter your score:\n");
	scanf("%lf", &temp1.score);

	//动态数组扩容
	if (*count >= *size) {
		*size = (*size) * 2;
		Student* pa = (Student*)realloc(*stu, sizeof(Student) * (*size));

		if (pa == NULL) {
			printf("Dynamic allocation failed!\n");
			return;
		}
		*stu = pa;
	}
	(*stu)[*count] = temp1;
	(*count)++;
	printf("Added successfully!\n");

}



//删除学生信息
void Del_Student(Student*stu, int*count)
{
	char id[20];
	printf("Please enter your student ID:\n");
	scanf("%s", id);

	int temp2 = Find_id(stu, *count, id);
	if (temp2 == -1) {
		printf("Student ID doesn't exist!\n");
		return;
	}
	for (int i = temp2; i < *count - 1; i++) {
		stu[i] = stu[i + 1];
	}
	(*count)--;
	printf("Deleted successfully!\n");

}

//修改学生信息
void Modify_Student(Student*stu, int count)
{
	char id[20];

	printf("Please enter the student ID you want to change:\n");
	scanf("%s", id);

	int temp3 = Find_id(stu, count, id);
	if (temp3 == -1) {
		printf("Student ID doesn't exist!\n");
		return;
	}

	int choice;

	printf("\n");
	printf("1.Change Name\n");
	printf("2.Change gender\n");
	printf("3.Change date of birth\n");
	printf("4.Change score\n");
	printf("Please choose\n");

	scanf("%d", &choice);
	switch (choice) {
		case 1:
			printf("Please enter a new name:\n");
			scanf("%s", stu[temp3].name);
			printf("Modification successful!\n");
			break;
	
		case 2:
			
			while (1) {
				printf("Please change the gender:\n");
				scanf("%s", stu[temp3].sex);
				if (strcmp(stu[temp3].sex, "F") == 0 || strcmp(stu[temp3].sex, "M") == 0 ||
					strcmp(stu[temp3].sex, "Female") == 0 || strcmp(stu[temp3].sex, "Male") == 0 ||
					strcmp(stu[temp3].sex, "female") == 0 || strcmp(stu[temp3].sex, "male") == 0) {
					break;
				}
				printf("Wrong gender input, please enter again!\n");
			}
			printf("Modification successful!\n");
			break;

		case 3:
			while (1) {
				printf("Please enter your new date of birth:\n");
				scanf("%d%d%d", &stu[temp3].year, &stu[temp3].month, &stu[temp3].day);

				if (Check_date(stu[temp3].year, stu[temp3].month, stu[temp3].day)) {
					break;
				}
				printf("Invalid date, please enter it again!\n");
			
			}
			printf("Modification successful!\n");
			break;

		case 4:
			printf("Please enter the new score:\n");
			scanf("%lf", &stu[temp3].score);

			printf("Modification successful!\n");
			break;

		default:
			printf("Input error!\n");

	}
	
}


//查找学生信息
void Search_Student(Student* stu, int count)
{
	char id[20];
	
	printf("Please enter your student ID:\n");
	scanf("%s", id);
	
	int temp4 = Find_id(stu, count, id);

	if (temp4 == -1) {
		printf("Student ID doesn't exist!\n");
		return;
	}

	printf("\n");

	printf("ID:%s\n", stu[temp4].id);
	printf("Name:%s\n", stu[temp4].name);
	printf("Gender:%s\n", stu[temp4].sex);
	printf("Date of Birth:%d %d %d\n", stu[temp4].year, stu[temp4].month, stu[temp4].day);
	printf("Score:%lf\n", stu[temp4].score);
	
}



//成绩排序（从高到低降序排列）
void Sort_Student(Student* stu, int count)
{
	for (int i = 0; i < count - 1; i++) {
		for (int j = 0; j < count - 1 - i; j++) {
			if (stu[j].score < stu[j + 1].score) {
				Student temp5 = stu[j];
				stu[j] = stu[j + 1];
				stu[j + 1] = temp5;
			}
		
		}
	}
	printf("Sorting complete!\n");

	Show_ALL(stu, count);
}


//筛选出成绩高于90分的学生并按成绩降序排列
void Excellent_Student(Student* stu, int count)
{
	Student Temp1[10000];
	int n = 0;
	for (int i = 0; i < count; i++) {
		if (stu[i].score >= 90) {
			Temp1[n++] = stu[i];
		}
	}
	if (n == 0) {
		printf("No students scored above 90!\n");
	}
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - 1 - i; j++) {
			if (Temp1[j].score < Temp1[j + 1].score) {
				Student temp5 = Temp1[j];
				Temp1[j] = Temp1[j + 1];
				Temp1[j + 1] = temp5;
			}
		
		}
	}

	printf("============================Excellent student (above 90 points)==================================================\n");
	

	Show_ALL(Temp1, n);

}



//筛选出成绩低于60分的学生并按成绩升序排列
void Fail_Student(Student* stu, int count)
{
	Student Temp2[10000];

	int n = 0;
	for (int i = 0; i < count; i++) {
		if (stu[i].score < 60) {
			Temp2[n++] = stu[i];
		}
	}
	if (n == 0) {
		printf("No students scored above 60!\n");
	}
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - 1 - i; j++) {
			if (Temp2[j].score > Temp2[j + 1].score) {
				Student temp6 = Temp2[j];
				Temp2[j] = Temp2[j + 1];
				Temp2[j + 1] = temp6;
			}

		}
	}

	printf("============================Struggling students (below 60 points)=================================================\n");

	Show_ALL(Temp2, n);
}



//保存文件
void Save_Student(Student* stu, int count)
{
	FILE* fp = fopen("student.txt", "r+");
	if (fp == NULL) {
		printf("Failed to save the file!\n");
		return;
	}
	//fwrite(stu, sizeof(Student), count, fp);

	for (int i = 0; i < count; i++)
	{
		fprintf(fp,
			"%s %s %s %d %d %d %.2lf\n",
			stu[i].id,
			stu[i].name,
			stu[i].sex,
			stu[i].year,
			stu[i].month,
			stu[i].day,
			stu[i].score);
	}



	fclose(fp);

	printf("Data saved successfully!\n");

}