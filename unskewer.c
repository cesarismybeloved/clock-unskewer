#define _XOPEN_SOURCE 700
#include <errno.h>
#include <fcntl.h>
#include <ftw.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define PINK      "\033[38;5;218m"
#define HOT_PINK  "\033[38;5;205m"
#define BLOOD     "\033[38;5;124m"
#define WHITE     "\033[1;38;5;255m"
#define RESET     "\033[0m"
#define TOLERANCE 15

static struct timespec times[2] = {
    { .tv_nsec = UTIME_NOW },
    { .tv_nsec = UTIME_NOW },
};
static time_t now;
static unsigned long total;
static int failed;
static int use_color;

static const char *clr(const char *code) {
    return use_color ? code : "";
}

static void report_fail(const char *path, int err) {
    failed = 1;
    fprintf(stderr, "%s[FAIL] : It was not possible to fix %s because of %s%s\n",
            clr(BLOOD), path, strerror(err), clr(RESET));
}

static int is_fresh(time_t t) {
    long long d = (long long)now - (long long)t;
    return d <= TOLERANCE && d >= -TOLERANCE;
}

static int visit(const char *path, const struct stat *sb,
                 int flag, struct FTW *ftw) {
    (void)flag; (void)ftw;

    if (sb && is_fresh(sb->st_mtime) && is_fresh(sb->st_atime))
        return 0;

    if (utimensat(AT_FDCWD, path, times, AT_SYMLINK_NOFOLLOW) == 0)
        total++;
    else
        report_fail(path, errno);

    return 0;
}

static void rule(const char *color) {
    printf("%s+", color);
    for (int i = 0; i < 60; i++)
        putchar('-');
    printf("+%s\n", clr(RESET));
}

static void print_github(void) {
    rule(clr(PINK));
    printf("%s| %sSource: https://github.com/cesarismybeloved/clock-unskewer%s |%s\n",
           clr(PINK), clr(HOT_PINK), clr(PINK), clr(RESET));
    rule(clr(PINK));
    printf("%sJust Monika %s♥%s\n", clr(WHITE), clr(HOT_PINK), clr(RESET));
}

static void walk(const char *target) {
    if (nftw(target, visit, 32, FTW_PHYS) == -1)
        report_fail(target, errno);
}

int main(int argc, char *argv[]) {
    use_color = isatty(STDOUT_FILENO);

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--github") == 0) {
            print_github();
            return 0;
        }
    }

    now = time(NULL);

    if (argc == 1) {
        walk(".");
    } else {
        for (int i = 1; i < argc; i++)
            walk(argv[i]);
    }

    printf("%s[UNSKEWED] : %lu fixed to actual time%s\n",
           clr(HOT_PINK), total, clr(RESET));
    return failed ? 1 : 0;
}
