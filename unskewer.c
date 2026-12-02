#define _XOPEN_SOURCE 700
#include <errno.h>
#include <fcntl.h>
#include <ftw.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define PINK       "\033[38;5;218m"
#define HOT_PINK   "\033[38;5;205m"
#define BLOOD      "\033[38;5;124m"
#define WHITE      "\033[1;38;5;255m"
#define RESET      "\033[0m"
#define TOLERANCE  15 /* segundos */

static struct timespec times[2];
static time_t now;
static unsigned long total;
static int use_color;

static const char *clr(const char *code) {
    return use_color ? code : "";
}

static int is_fresh(time_t t) {
    long long d = (long long)now - (long long)t;
    if (d < 0) d = -d;
    return d <= TOLERANCE;
}

static int visit(const char *path, const struct stat *sb,
                 int flag, struct FTW *ftw) {
    (void)flag; (void)ftw;

    /* pula se mtime e atime já estão dentro da tolerância */
    if (sb && is_fresh(sb->st_mtime) && is_fresh(sb->st_atime))
        return 0;

    if (utimensat(AT_FDCWD, path, times, AT_SYMLINK_NOFOLLOW) == 0) {
        total++;
    } else {
        fprintf(stderr, "%s[FAIL] : It was not possible to fix %s because of %s%s\n",
                clr(BLOOD), path, strerror(errno), clr(RESET));
    }
    return 0;
}

static void print_github(void) {
    const char *pink = clr(PINK), *hot = clr(HOT_PINK);
    const char *white = clr(WHITE), *reset = clr(RESET);

    printf("%s+", pink);
    for (int i = 0; i < 60; i++) putchar('-');
    printf("+%s\n", reset);

    printf("%s| %sSource: https://github.com/cesarismybeloved/clock-unskewer%s |%s\n",
           pink, hot, pink, reset);

    printf("%s+", pink);
    for (int i = 0; i < 60; i++) putchar('-');
    printf("+%s\n", reset);

    printf("%s%sJust Monika %s♥%s\n", white, "", hot, reset);
}

int main(int argc, char *argv[]) {
    const char *target = ".";
    use_color = isatty(STDOUT_FILENO);

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--github") == 0) {
            print_github();
            return 0;
        }
        target = argv[i];
    }

    now = time(NULL);
    times[0].tv_nsec = UTIME_NOW;
    times[1].tv_nsec = UTIME_NOW;

    if (nftw(target, visit, 32, FTW_PHYS) == -1) {
        fprintf(stderr, "%s[FAIL] : It was not possible to fix %s because of %s%s\n",
                clr(BLOOD), target, strerror(errno), clr(RESET));
        return 1;
    }

    printf("%s[UNSKEWED] : %lu fixed to actual time%s\n",
           clr(HOT_PINK), total, clr(RESET));
    return 0;
}
