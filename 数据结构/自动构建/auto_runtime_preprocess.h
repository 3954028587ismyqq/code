#ifndef AUTO_PREPROCESS_SKIP_CODE
// auto_runtime_preprocess.h
#ifndef AUTO_RUNTIME_PREPROCESS_H
#define AUTO_RUNTIME_PREPROCESS_H
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include <ctime>
#include <sys/stat.h>
#include <unistd.h>
inline std::string trim(const std::string& str) {
	size_t first = str.find_first_not_of(" \t\r\n");
	if (first == std::string::npos) return "";
	size_t last = str.find_last_not_of(" \t\r\n");
	return str.substr(first, last - first + 1);
}

inline bool startsWith(const std::string& str, const std::string& prefix) {
	return str.size() >= prefix.size() && str.compare(0, prefix.size(), prefix) == 0;
}

inline long getFileMtime(const std::string& filename) {
	struct stat st;
	if (stat(filename.c_str(), &st) == 0) {
		return st.st_mtime;
	}
	return -1;
}

inline bool fileExists(const std::string& path) {
	struct stat st;
	return stat(path.c_str(), &st) == 0;
}

inline std::string extractHeaderName(const std::string& line) {
	size_t hashPos = line.find('#');
	if (hashPos == std::string::npos) return "";
	size_t includePos = line.find("include", hashPos + 1);
	if (includePos == std::string::npos) return "";
	size_t afterInclude = includePos + 7; // strlen("include")
	while (afterInclude < line.size() && (line[afterInclude] == ' ' || line[afterInclude] == '\t'))
		++afterInclude;
	if (afterInclude >= line.size()) return "";
	char openChar = line[afterInclude];
	if (openChar != '<' && openChar != '"') return "";
	char closeChar = (openChar == '<') ? '>' : '"';
	size_t closePos = line.find(closeChar, afterInclude + 1);
	if (closePos == std::string::npos) return "";
	return line.substr(afterInclude + 1, closePos - afterInclude - 1);
}

inline bool isAllowedHeader(const std::string& header) {
	static const std::set<std::string> allowedHeaders = {
		"auto_runtime_preprocess"
	};
	if (allowedHeaders.find(header) != allowedHeaders.end())
		return true;
	if (header.size() > 2 && header.substr(header.size() - 2) == ".h") {
		std::string baseName = header.substr(0, header.size() - 2);
		if (allowedHeaders.find(baseName) != allowedHeaders.end())
			return true;
	}
	if (allowedHeaders.find(header + ".h") != allowedHeaders.end())
		return true;

	return false;
}

inline std::string processLine(const std::string& line) {
	std::string trimmed = trim(line);
	if (trimmed.empty() || trimmed[0] != '#') return line;
	size_t hashPos = line.find('#');
	size_t nonSpace = line.find_first_not_of(" \t", hashPos + 1);
	if (nonSpace == std::string::npos) return line;
	if (line.compare(nonSpace, 7, "include") != 0) return line;
	std::string header = extractHeaderName(line);
	if (header.empty() || isAllowedHeader(header)) {
		return line;
	}
	return "// [AUTO_PREPROCESS_REMOVED] " + line;
}

inline bool createTempFile(const std::string& srcFile, const std::string& tempFile) {
	std::ifstream in(srcFile);
	if (!in.is_open()) {
		std::cerr << "[AutoPreprocess] Error: cannot open source file " << srcFile << std::endl;
		return false;
	}
	std::ofstream out(tempFile, std::ios::trunc);
	if (!out.is_open()) {
		std::cerr << "[AutoPreprocess] Error: cannot create temp file " << tempFile << std::endl;
		return false;
	}
	std::string line;
	while (std::getline(in, line)) {
		out << processLine(line) << "\n";
	}
	in.close();
	out.close();
	return true;
}

inline void restoreIncludedLines(const std::string& file) {
	std::ifstream in(file);
	if (!in.is_open()) return;
	std::string content;
	std::string line;
	const std::string marker = "[AUTO_PREPROCESS_REMOVED]";
	while (std::getline(in, line)) {
		size_t pos = line.find(marker);
		if (pos != std::string::npos) {
			size_t afterMarker = pos + marker.size();
			while (afterMarker < line.size() && (line[afterMarker] == ' ' || line[afterMarker] == '\t'))
				++afterMarker;
			content += line.substr(afterMarker) + "\n";
		} else {
			content += line + "\n";
		}
	}
	in.close();
	std::ofstream out(file, std::ios::trunc);
	out << content;
	out.close();
}
class AutoRuntimePreprocessor {
public:
	AutoRuntimePreprocessor() {
		const char* base = __BASE_FILE__;
		if (!base) return;
		std::string srcFile(base);
		std::string dstFile = srcFile;
		size_t pos = dstFile.rfind(".cpp");
		if (pos != std::string::npos) {
			dstFile.replace(pos, 4, "2.cpp");
		} else {
			dstFile += "2.cpp";
		}
		long srcTime = getFileMtime(srcFile);
		long dstTime = getFileMtime(dstFile);
		if (dstTime < 0 || srcTime > dstTime) {
			std::cout << "[AutoPreprocess] Generating " << dstFile << " from " << srcFile << " ..." << std::endl;
			std::string tempFile = srcFile;
			size_t dotPos = tempFile.find_last_of('.');
			if (dotPos != std::string::npos) {
				tempFile.insert(dotPos, "_temp");
			} else {
				tempFile += "_temp.cpp";
			}
			if (!createTempFile(srcFile, tempFile)) return;
			std::string cmd = "g++ -E -P -undef -fdirectives-only -DAUTO_PREPROCESS_SKIP_CODE \"" + tempFile + "\" -o \"" + dstFile + "\"";
			int ret = std::system(cmd.c_str());
			std::remove(tempFile.c_str());
			if (ret != 0) {
				std::cerr << "[AutoPreprocess] Warning: failed to execute command." << std::endl;
				return;
			}
			restoreIncludedLines(dstFile);
			std::cout << "[AutoPreprocess] Done." << std::endl;
		}
	}
};

static AutoRuntimePreprocessor autoPreprocessorInstance;
#endif // AUTO_RUNTIME_PREPROCESS_H
#endif // AUTO_PREPROCESS_SKIP_CODE
