#pragma once
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

inline string readContentFromFile(string path)
{
	string content;
	string line;
	ifstream file(path);
	
	while (getline(file, line))
	{
		content.append(line);
		content.append("\n");
	}

	return content;
}

/// <summary>
/// Turns a string into a const char*. Size of string content must not exceed 64 chars.
/// </summary>
/// <param name="in"></param>
/// <returns></returns>
inline const char* stringToConstCharPtr_64(string in)
{
	char buf[64];
	strncpy_s(buf, &in[0], sizeof(buf) - 1);
	buf[sizeof(buf) - 1] = '\0';
	const char* out = buf;
	return out;
}

inline string getFolderFromPath(string path)
{
	int i = path.find_last_of('/');
	return path.substr(0, i);
}

inline void replaceAll(std::string& str, const std::string& from, const std::string& to) {
	if (from.empty())
		return;
	size_t start_pos = 0;
	while ((start_pos = str.find(from, start_pos)) != std::string::npos) {
		str.replace(start_pos, from.length(), to);
		start_pos += to.length(); // In case 'to' contains 'from', like replacing 'x' with 'yx'
	}
}