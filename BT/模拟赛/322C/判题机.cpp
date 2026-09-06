#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/resource.h>
#include <cstring>
#include <vector>
#include <sstream>

// 判题结果枚举
enum JudgeResult {
	ACCEPTED,       // 通过
	WRONG_ANSWER,   // 答案错误
	TIME_LIMIT_EXCEEDED, // 超时
	RUNTIME_ERROR,  // 运行错误
	COMPILE_ERROR,  // 编译错误
	SYSTEM_ERROR    // 系统错误
};

// 将结果转换为字符串
std::string resultToString(JudgeResult res) {
	switch (res) {
		case ACCEPTED: return "Accepted";
		case WRONG_ANSWER: return "Wrong Answer";
		case TIME_LIMIT_EXCEEDED: return "Time Limit Exceeded";
		case RUNTIME_ERROR: return "Runtime Error";
		case COMPILE_ERROR: return "Compile Error";
		case SYSTEM_ERROR: return "System Error";
		default: return "Unknown";
	}
}

// 比较两个文件内容是否完全一致
bool compareFiles(const std::string& file1, const std::string& file2) {
	std::ifstream f1(file1, std::ios::binary);
	std::ifstream f2(file2, std::ios::binary);

	if (!f1.is_open() || !f2.is_open()) {
		return false;
	}

	// 逐字节比较
	char c1, c2;
	while (f1.get(c1) && f2.get(c2)) {
		if (c1 != c2) {
			return false;
		}
	}

	// 检查是否同时到达文件末尾
	return f1.eof() && f2.eof();
}

// 核心判题函数
JudgeResult runTestCase(
	const std::string& execFile,
	const std::string& inputFile,
	const std::string& outputFile,
	const std::string& userOutputFile,
	int timeLimitSec,
	int memoryLimitKB
	) {
	pid_t pid = fork();
	if (pid < 0) {
		return SYSTEM_ERROR;
	}

	if (pid == 0) {
		// 子进程：执行用户程序

		// 1. 设置资源限制
		struct rlimit rl;

		// 时间限制 (CPU时间)
		rl.rlim_cur = timeLimitSec;
		rl.rlim_max = timeLimitSec + 1; // 稍微宽限一点用于清理
		setrlimit(RLIMIT_CPU, &rl);

		// 内存限制
		rl.rlim_cur = memoryLimitKB * 1024;
		rl.rlim_max = memoryLimitKB * 1024;
		setrlimit(RLIMIT_AS, &rl);

		// 2. 重定向标准输入输出
		freopen(inputFile.c_str(), "r", stdin);
		freopen(userOutputFile.c_str(), "w", stdout);
		freopen("/dev/null", "w", stderr); // 忽略标准错误，或重定向到日志

		// 3. 执行程序
		execl(execFile.c_str(), execFile.c_str(), NULL);

		// 如果execl失败
		exit(EXIT_FAILURE);
	} else {
		// 父进程：监控子进程
		int status;
		struct rusage usage;

		// 等待子进程结束
		wait4(pid, &status, 0, &usage);

		if (WIFEXITED(status)) {
			int exitCode = WEXITSTATUS(status);

			// 检查是否因信号终止（如SIGXCPU超时, SIGSEGV段错误）
			// 注意：wait4返回后，如果是正常退出，我们需要检查是否是因为资源限制被kill
			// 但在Linux中，如果超过RLIMIT_CPU，通常会收到SIGXCPU然后终止

			// 更准确的超时判断通常结合时间戳或专门的沙箱，这里简化处理
			// 如果exitCode非0，可能是运行时错误或编译后的逻辑错误
			if (exitCode != 0) {
				// 区分是超时还是其他错误比较困难，简单起见，如果非0且没有明显segfault信号，暂定为RE
				// 实际OJ会检查signal
				return RUNTIME_ERROR;
			}

			// 检查是否因信号终止
			if (WIFSIGNALED(status)) {
				int sig = WTERMSIG(status);
				if (sig == SIGXCPU || sig == SIGKILL) { // SIGKILL可能由外部OOM killer发出
					return TIME_LIMIT_EXCEEDED;
				}
				return RUNTIME_ERROR;
			}

			// 4. 比对输出
			if (compareFiles(userOutputFile, outputFile)) {
				return ACCEPTED;
			} else {
				return WRONG_ANSWER;
			}

		} else if (WIFSIGNALED(status)) {
			int sig = WTERMSIG(status);
			if (sig == SIGXCPU || sig == SIGALRM) {
				return TIME_LIMIT_EXCEEDED;
			}
			return RUNTIME_ERROR;
		}
	}
	return SYSTEM_ERROR;
}

int main(int argc, char* argv[]) {
	if (argc < 5) {
		std::cerr << "Usage: ./judge <source.cpp> <input.txt> <output.txt> <time_limit_sec> [memory_limit_kb]" << std::endl;
		return 1;
	}

	std::string sourceFile = argv;
	std::string inputFile = argv;
	std::string standardOutputFile = argv;
	int timeLimit = std::stoi(argv);
	int memoryLimit = 256 * 1024; // 默认256MB
	if (argc > 5) {
		memoryLimit = std::stoi(argv);
	}

	// 生成临时文件名
	std::string execFile = "./temp_executable_" + std::to_string(getpid());
	std::string userOutputFile = "./temp_user_output_" + std::to_string(getpid());

	std::cout << "Starting Judge..." << std::endl;
	std::cout << "Compiling..." << std::endl;

	// 1. 编译
	if (!compileSource(sourceFile, execFile)) {
		std::cout << "Result: " << resultToString(COMPILE_ERROR) << std::endl;
		return 0;
	}

	std::cout << "Running..." << std::endl;

	// 2. 运行并判题
	JudgeResult res = runTestCase(execFile, inputFile, standardOutputFile, userOutputFile, timeLimit, memoryLimit);

	std::cout << "Result: " << resultToString(res) << std::endl;

	// 3. 清理临时文件
	remove(execFile.c_str());
	remove(userOutputFile.c_str());

	return 0;
}

