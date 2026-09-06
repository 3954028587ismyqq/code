
#include <stdio.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

int main() {
	// 初始化 OpenSSL 库
	SSL_library_init();
	SSL_load_error_strings();
	OpenSSL_add_all_algorithms();
	
	// 创建 SSL 上下文
	const SSL_METHOD* method = TLS_client_method();
	SSL_CTX* ctx = SSL_CTX_new(method);
	
	if (!ctx) {
		ERR_print_errors_fp(stderr);
		return 1;
	}
	
	printf("OpenSSL 库链接成功！\n");
	printf("OpenSSL 版本: %s\n", OpenSSL_version(OPENSSL_VERSION));
	
	// 清理资源
	SSL_CTX_free(ctx);
	EVP_cleanup();
	
	return 0;
}

