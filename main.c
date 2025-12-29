/*
 * zk — a tiny helper for plain-text notes
 *
 * This program exists to remove friction from working with
 * simple, filesystem-based notes (Zettelkasten style).
 *
 * It creates files, names them, and opens them in your editor.
 * It does not manage content, enforce structure, or store data.
 *
 * Notes are plain text. The filesystem is the database.
 * If you delete this program, your notes still work.
 *
 * Philosophy:
 *  - automate repetition, not thinking
 *  - prefer clarity over features
 *  - avoid lock-in
 *
 * See README.md for usage and design rationale.
 */

// Define help usages message
#define ZK_PRINT_STR_HELP_MSG \
	printf("zk - a minimal Zettelkasten-style note tool\n\n"); \
	printf("USAGES:\n"); \
	printf("zk <command> [options]\n\n"); \
	printf("COMMANDS:\n\n"); \
	printf("init - Initalize a zk workspace in $ZK_WD (default is $HOME/notes)\n\n"); \
	printf("PHILOSOPHY:\n"); \
	printf("- Notes are plan text files.\n"); \
	printf("- The filesystem is the database.\n"); \
	printf("- Automate repetition, not thinking.\n"); \
	printf("- Prefer clearity over features.\n"); \
	printf("- Avoid lock-in.\n\n"); \
	printf("ENVIORMENT:\n"); \
	printf("EDITOR Editor used to open notes (required foir `new` and `open`)\n\n"); \
	printf("SEE ALSO:\n"); \
	printf("README.md for design rationale and extended usages example.\n"); \


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>


static int cmd_init(void) {
	// ZK_WD users can change their disired dir by setting up this enviorment
	char *zk_wd_env = getenv("ZK_WD");
	// fallback to $HOME env append /notes dir
	if (zk_wd_env == NULL) {
		zk_wd_env = getenv("HOME");
		
	}
	printf("creating note working dir at %s", zk_wd_env);
	int ret = mkdir(zk_wd_env, 0777);
	if (ret < 0) {
		fprintf(stderr, "failed to create working dir at ZK_WD=%s\n", zk_wd_env);
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}

int main(int argc, char** argv) {
	if (argc < 2) {
		ZK_PRINT_STR_HELP_MSG;
		return EXIT_FAILURE;
	}

	char* command = argv[1];

	if (strcmp(command, "init") == 0) {
		return cmd_init();
	}

	return EXIT_SUCCESS;
}
