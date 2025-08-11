#include"CFile.h"

vector<string> CFile::splitString(const string& str) {
	vector<string> tokens;
	string token;
	istringstream iss(str);
	while (iss >> token) {
		tokens.push_back(token);
	}
	return tokens;
}

vector<GCP> CFile::loadData(const char* fl) {  
    vector<GCP> gcps;
    ifstream file(fl);
    string line;

    if (file) {
        while (getline(file, line)) {
            // 移除行首行尾的空白
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.empty()) continue;  // 跳过空行

            vector<string> strs = splitString(line);

            // 检查字段数量
            if (strs.size() < 4) {
                cerr << "跳过无效行: " << line << endl;
                continue;
            }

            try {
                GCP tmp;
                tmp.X = stod(strs[0]);
                tmp.Y = stod(strs[1]);
                tmp.x = stod(strs[4]);
                tmp.y = stod(strs[5]);
                

                gcps.push_back(tmp);
            }
            catch (const exception& e) {
                cerr << "解析错误: " << e.what()
                    << " 在行: " << line << endl;
            }
        }
    }
    else {
        cerr << "无法打开文件: " << fl << endl;
    }
    return gcps;
}


