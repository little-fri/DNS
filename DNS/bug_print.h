void print_debug(struct DNS& dns, const char* message, int level) {
	if (dns.params.debug_level >= level) {
		printf("DEBUG[%d]: %s\n", level, message);
	}
}
