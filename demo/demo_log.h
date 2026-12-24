/*
 * Print to the screen and also write the same text to a log file.
 * Used by the demo programs only.
 */
#ifndef DEMO_LOG_H
#define DEMO_LOG_H

#include <stdarg.h>
#include <stdio.h>

static FILE *log_file;

/* Call once, before fork(). On failure the output goes to the screen only */
static inline void log_open(const char *path)
{
	log_file = fopen(path, "w");
	if (!log_file) {
		perror(path);
		return;
	}

	/* Write out every line at once, so Ctrl+C does not lose the log */
	setvbuf(log_file, NULL, _IOLBF, 0);
}

/* Same arguments as printf() */
__attribute__((format(printf, 1, 2)))
static inline void log_printf(const char *fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	vprintf(fmt, args);
	va_end(args);

	if (log_file) {
		va_start(args, fmt);
		vfprintf(log_file, fmt, args);
		va_end(args);
	}
}

#endif /* DEMO_LOG_H */
