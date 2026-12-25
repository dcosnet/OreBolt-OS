/*
 * log_manager.c -- OreBolt OS structured logging (implements log_manager.h)
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Structured logs go to the path given to log_init() (normally
 * /data/vault/syslog.log). When the file passes LOG_ROTATE_BYTES it is
 * renamed to <path>.1 (one generation kept) and a new file is started.
 * Before log_init() succeeds -- or if it fails -- log_write() falls back
 * to stderr so messages are never silently lost.
 *
 * Failure records are appended, binary, to LOG_FAILURE_PATH with an
 * fdatasync() per record: { uint32 magic, uint32 code, int64 unix time,
 * uint32 len, blob[len] }.
 */
#include "log_manager.h"

#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/stat.h>

#define LOG_ROTATE_BYTES   (64L * 1024L)
#define LOG_FAILURE_PATH   "/data/vault/failures.dat"
#define LOG_FAILURE_MAGIC  0x4F424652u /* "OBFR" */

static FILE *log_fp;
static char log_path[256];
static pthread_mutex_t log_lock = PTHREAD_MUTEX_INITIALIZER;

static const char *level_name(log_level_t lvl)
{
    static const char *names[] = { "TRACE", "DEBUG", "INFO", "WARN", "ERROR", "FATAL" };
    return (lvl >= LOG_TRACE && lvl <= LOG_FATAL) ? names[lvl] : "?";
}

int log_init(const char *path)
{
    if (!path || !*path)
        return -1;
    pthread_mutex_lock(&log_lock);
    if (log_fp)
        fclose(log_fp);
    snprintf(log_path, sizeof(log_path), "%s", path);
    log_fp = fopen(log_path, "a");
    int rc = log_fp ? 0 : -1;
    pthread_mutex_unlock(&log_lock);
    return rc;
}

void log_close(void)
{
    pthread_mutex_lock(&log_lock);
    if (log_fp) {
        fflush(log_fp);
        fclose(log_fp);
        log_fp = NULL;
    }
    pthread_mutex_unlock(&log_lock);
}

/* Caller holds log_lock. */
static void rotate_if_needed(void)
{
    if (!log_fp)
        return;
    long size = ftell(log_fp);
    if (size < LOG_ROTATE_BYTES)
        return;
    char old[sizeof(log_path) + 3];
    snprintf(old, sizeof(old), "%s.1", log_path);
    fclose(log_fp);
    (void)rename(log_path, old);
    log_fp = fopen(log_path, "a");
}

void log_write(log_level_t lvl, const char *module, const char *fmt, ...)
{
    char stamp[32];
    time_t now = time(NULL);
    struct tm tm;
    localtime_r(&now, &tm);
    strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", &tm);

    pthread_mutex_lock(&log_lock);
    FILE *out = log_fp ? log_fp : stderr;
    fprintf(out, "%s [%s] %s: ", stamp, level_name(lvl), module ? module : "-");
    va_list ap;
    va_start(ap, fmt);
    vfprintf(out, fmt, ap);
    va_end(ap);
    fputc('\n', out);
    fflush(out);
    if (out == log_fp)
        rotate_if_needed();
    pthread_mutex_unlock(&log_lock);
}

int log_failure_record(uint32_t code, const void *blob, size_t len)
{
    if (len && !blob)
        return -1;
    if (len > UINT32_MAX)
        return -1;
    int fd = open(LOG_FAILURE_PATH, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0600);
    if (fd < 0)
        return -1;

    struct {
        uint32_t magic;
        uint32_t code;
        int64_t  when;
        uint32_t len;
    } __attribute__((packed)) hdr = { LOG_FAILURE_MAGIC, code, (int64_t)time(NULL), (uint32_t)len };

    int rc = 0;
    if (write(fd, &hdr, sizeof(hdr)) != (ssize_t)sizeof(hdr))
        rc = -1;
    else if (len && write(fd, blob, len) != (ssize_t)len)
        rc = -1;
    if (fdatasync(fd) != 0)
        rc = -1;
    close(fd);
    return rc;
}
