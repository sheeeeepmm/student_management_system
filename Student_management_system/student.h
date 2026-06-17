#pragma once
#ifndef STUDENT_H
#define STUDENT_H

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#define PWD "280310"

typedef struct Student {
	char id[20];
	char name[30];
	char sex[20];
	int year;
	int month;
	int day;
	double score;

}Student;


//声明函数

int login();//登录系统
void menu();//系统菜单

int Orleap(int year);//判断闰年
int Check_date(int year, int month, int day);//检查出生日期是否符合规范

int Find_id(Student* stu, int count, char id[]);//查找学号服务于增删改查

void Read_File(Student** stu, int* count, int* size);//读取文件
void Save_Student(Student* stu, int count);//保存文件

void Show_ALL(Student* stu, int count);//显示学生全部信息
void Add_Student(Student** stu, int* count, int* size);//增加学生信息
void Del_Student(Student* stu, int* count);//删除学生信息
void Modify_Student(Student* stu, int count);//修改学生信息
void Search_Student(Student* stu, int count);//查找学生信息

void Sort_Student(Student* stu, int count);//成绩降序排列
void Excellent_Student(Student* stu, int count);//筛选出成绩高于90分的学生并按成绩降序排列
void Fail_Student(Student* stu, int count);//筛选出成绩低于60分的学生并按成绩升序排列

#endif
