#pragma once
#include<iostream>
#include<vector>
#include<fstream>
#include"ImageRegistration.h"


using namespace std;

class CFile {
public:
	vector<string> splitString(const string& str);
	vector<GCP> loadData(const char* fl);
};