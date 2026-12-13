#define _DEFAULT_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/sysctl.h>
#include <sys/utsname.h>
#include <string.h>
#include <locale.h>
#include <pwd.h>
#include <sys/types.h>
#if defined(__FreeBSD__)
    #include <osreldate.h>
    #include <sys/cpuset.h>
#elif defined(__linux__)
    #include <sys/param.h>
    #include <sys/types.h>
    #include <sys/sysinfo.h>
#endif
//#define COLOR "\033[48;2;R;G;B"
#define BK "\x1B[38;2;02;02;02;48;2;22;22;22m"
#define RD "\x1B[31m"
#define GN "\x1B[32m"
#define YL "\x1B[33m"
#define BL "\x1B[34m"
#define MG "\x1B[35m"
#define CY "\x1B[36m"
#define WH "\x1B[40;37m"
#define NO "\x1B[0m" 
#define DGR "\033[48;2;22;22;22;38;2;36;36;36m"
#define GR "\033[48;2;22;22;22;38;2;63;63;63m"
#define FLAME "\033[48;2;133;0;0;38;2;43;0;0m"
#define CLEAR "\033[2J\033[1;1H"
#define PLACEHOLDER "[Hyperlink blocked]"
#define ver "26.10.11"
static int cores = 1;
static int allcores = 1;
static char os_userland[128] = "Unknown";
static char kernvers[64] = "NaN";
static char uservers[64] = "NaN";
static char buildid[128] = "NaN";
static double max_freq_mhz = 0.0;
static char procname[256] = "Unknown CPU";
struct utsname buffer;

int
pages_size_valid(long p, long s) {
    return (p > 0 && s > 0);
}

static void
detect_userland_os(void)
{
    if (access("/etc/HBSD", F_OK) == 0) {
        snprintf(os_userland, sizeof(os_userland), "HazardBSD");
        return;
    }
    FILE *fp = fopen("/etc/os-release", "r");
    if (!fp) fp = fopen("/usr/lib/os-release", "r");
    if (fp) {
        char line[256];
        while (fgets(line, sizeof(line), fp)) {
            if (strncmp(line, "NAME=", 5) == 0) {
                char *val = line + 5;
                size_t len = strlen(val);
                while (len > 0 && (val[len - 1] == '\n' || val[len - 1] == '\r' || val[len - 1] == '"')) {
                    val[--len] = '\0';
                }
                if (*val == '"') val++;
                snprintf(os_userland, sizeof(os_userland), "%s", val);
                fclose(fp);
                return;
            }
        }
        fclose(fp);
    }
#if defined(__linux__)
    snprintf(os_userland, sizeof(os_userland), "GNU/%s", buffer.sysname);
#else
    snprintf(os_userland, sizeof(os_userland), "%s", buffer.sysname);
#endif
}


#if defined(__FreeBSD__)
static void
native_bsd_versions(void)
{
    size_t len = sizeof(buildid);
    if (sysctlbyname("kern.build_id", buildid, &len, NULL, 0) != 0) {
        snprintf(buildid, sizeof(buildid), "NaN");
    }
    int krel = 0;
    size_t klen = sizeof(krel);
    if (sysctlbyname("kern.osreldate", &krel, &klen, NULL, 0) == 0) {
        snprintf(kernvers, sizeof(kernvers), "%d", krel);
    }
    snprintf(uservers, sizeof(uservers), "%d", getosreldate());
}
#endif

int
bsdfetch(void) {
    //# ram n swap
    long pages = sysconf(_SC_PHYS_PAGES);
    #if defined(_SC_PAGESIZE)
    long page_size = sysconf(_SC_PAGESIZE);
    #else
    long page_size = sysconf(_SC_PAGE_SIZE); 
    #endif
    long long total_ram_mb = 0;
    if (pages_size_valid(pages, page_size)) {
        total_ram_mb = ((long long)pages * page_size) / (1024 * 1024);
    }
    long long total_swap_mb = 0;
    #if defined(__linux__)
    struct sysinfo s_info;
    if (sysinfo(&s_info) == 0) {
        total_swap_mb = ((long long)s_info.totalswap * s_info.mem_unit) / (1024 * 1024);
    }
    #elif defined(__FreeBSD__) || defined(__DragonFly__)
    unsigned long total_swap_bytes = 0;
    size_t swap_len = sizeof(total_swap_bytes);
    if (sysctlbyname("vm.swap_total", &total_swap_bytes, &swap_len, NULL, 0) == 0) {
        total_swap_mb = (long long)total_swap_bytes / (1024 * 1024);
    }
    #elif defined(__NetBSD__) || defined(__OpenBSD__)
    int mib[3];
    size_t len;
    mib[0] = CTL_VM;
    mib[1] = VM_SWAPUSAGE;
    struct {
        int64_t total;
        int64_t reserved;
        int64_t allocated;
    } swap_info;
    len = sizeof(swap_info);
    if (sysctl(mib, 2, &swap_info, &len, NULL, 0) == 0) {
        total_swap_mb = swap_info.total / (1024 * 1024);
    }
    #else
    total_swap_mb = 0; 
    #endif
    //# misc
    //# Get username
    const char *user = getenv("USER");
    if (!user || !*user) user = getenv("LOGNAME");
    if (!user || !*user) {
        struct passwd *pw = getpwuid(getuid());
        if (pw && pw->pw_name && *pw->pw_name) user = pw->pw_name;
    }
    if (!user || !*user) user = "anon";
    //# Get shell and tty
    char *tty_dev = ttyname(0);
    if (!tty_dev) tty_dev = PLACEHOLDER;
    char *shell = getenv("SHELL");
    if (!shell) shell = PLACEHOLDER;
    size_t num = strlen(user) + 4;
    char *str = (char *)malloc(num + 1);
    if (str != NULL) {
        memset(str, 'x', num); 
        str[num] = '\0';
    } else {
        str = "xx";
    }
    //# show info
    printf("%s┌──────┤ Hazard ├──────┐%s X %s\n",FLAME,NO, user);
    printf("%s│ &#Xx   x****x X****x │%s X%s \n",FLAME,NO, str);
    printf("%s│ #...$  #..... #....X │%s X OS on Kernel - %s on %s\n",FLAME,NO, os_userland, buffer.sysname);
    printf("%s│ @#X#@x ^====x #....X │%s X Release - %s\n",FLAME,NO, buffer.release);
    printf("%s│ #....# .....# #....X │%s X Proc, Arch - %s %s\n",FLAME,NO, procname, buffer.machine);
    printf("%s│ &$$$X^ ^xxxx^ #xxxx^ │%s X Nodename - %s\n",FLAME,NO, buffer.nodename);
    printf("%s│xx  x   x   xx_xx xxxx│%s X Version - %s\n",FLAME,NO, buffer.version);
    printf("%s│X X X _X_X_ X^X^X X===│%s X Shell at Input - %s at %s\n",FLAME,NO,shell,tty_dev);
    printf("%s│X  XX X* *X X X X Xxxx│%s X Freq * Cores - %.2f MHZ * %d CORES\n",FLAME,NO,max_freq_mhz, cores);
    printf("%s└──────────────────────┘%s X Total Ram + Swap Vol - %lld + %lld MB\n",FLAME,NO, total_ram_mb, total_swap_mb);
    #if defined(__FreeBSD__)
        printf("                         X FreeBSD Kernel - %s\n", kernvers);
        printf("                         X FreeBSD Userland - %s\n", uservers);
        if (access("/etc/HBSD", F_OK) == 0) {
            printf("                         X HazardBSD ver - Rolling proto\n");
        }
    #endif
    printf("%sxX%sxX%sxX%sxX%sxX%sxX%sxX%sxX%sxX%sxX%sxX%sxX X bname ver - [%s]\n",BK,DGR,GR,WH,RD,YL,GN,CY,BL,MG,FLAME,NO,ver);
    
    if (str != NULL && strcmp(str, "xx") != 0) free(str);
    return 0;
}
int
main(int argc, char *argv[]){
    #if defined(__linux__)
    FILE *fp = fopen("/sys/devices/system/cpu/cpu0/cpufreq/cpuinfo_max_freq", "r");
    if (fp) {
        unsigned int max_freq_khz = 0;
        if (fscanf(fp, "%u", &max_freq_khz) == 1) {
            max_freq_mhz = max_freq_khz / 1000.0;
        }
        fclose(fp);
    }
    FILE *cpuinfo = fopen("/proc/cpuinfo", "r");
    if (cpuinfo) {
        char line[256];
        while (fgets(line, sizeof(line), cpuinfo)) {
            if (strncmp(line, "model name", 10) == 0) {
                char *colon = strchr(line, ':');
                if (colon) {
                    colon++;
                    while (*colon == ' ' || *colon == '\t') colon++;
                    colon[strcspn(colon, "\r\n")] = '\0';
                    snprintf(procname, sizeof(procname), "%s", colon);
                    break;
                }
            }
        }
        fclose(cpuinfo);
    }
    #else
    #if defined(__FreeBSD__)
    int clockrate = 0;
    size_t clock_len = sizeof(clockrate);
    if (sysctlbyname("hw.clockrate", &clockrate, &clock_len, NULL, 0) == 0) {
        max_freq_mhz = (double)clockrate;
    }
    size_t proclen = sizeof(procname);
    if (sysctlbyname("hw.model", procname, &proclen, NULL, 0) != 0) {
            snprintf(procname, sizeof(procname), "Unknown CPU");
    }
    #else
    int mib_model[2] = {CTL_HW, HW_MODEL};
    size_t proclen = sizeof(procname);
    if (sysctl(mib_model, 2, procname, &proclen, NULL, 0) != 0) {
        snprintf(procname, sizeof(procname), "Unknown CPU");
    }
    #endif
    size_t plen = strlen(procname);
    while (plen > 0 && (procname[plen - 1] == ' ' || procname[plen - 1] == '\t' || procname[plen - 1] == '\n')) {
        procname[--plen] = '\0';
    }
    #endif
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");
    if (uname(&buffer) != 0) {
        perror("bname: uname failed");
        return 1;
    }
    detect_userland_os();
    #if defined(__linux__)
    cores = sysconf(_SC_NPROCESSORS_ONLN);
    allcores = sysconf(_SC_NPROCESSORS_CONF);
    #else
    int num_cpus = 1;
    size_t cpu_len = sizeof(num_cpus);
    if (sysctlbyname("kern.smp.cpus", &num_cpus, &cpu_len, NULL, 0) == 0) {
        cores = num_cpus;
    }
    int max_cpus = num_cpus;
    cpu_len = sizeof(max_cpus);
    if (sysctlbyname("kern.smp.maxcpus", &max_cpus, &cpu_len, NULL, 0) == 0) {
        allcores = max_cpus;
    } else {
        allcores = cores;
    }
    #endif
    if (cores < 1) cores = 1;
    #if defined(__FreeBSD__)
        native_bsd_versions();  
    #endif
    if (argc == 1) {
        printf("%s\n", buffer.sysname);
        return 0;
    }
    int opts;
    char *arg = "AabFKmNnoprsUv?";
    while((opts = getopt(argc, argv, arg)) != -1){
        switch(opts){
            case 'A':
                printf("%d / %d ", cores, allcores);
                break;
            case 'a':
                printf("%s %s %s %s %s\n", buffer.sysname, buffer.nodename, buffer.release, buffer.version, buffer.machine);
                break; 
            case 'b':
                printf("%s ", buildid);
                break;
            case 'F':
                bsdfetch();
                return 0;
            case 'K':
                printf("%s ", kernvers);
                break;
            case 'm':
                printf("%s ", buffer.machine);
                break;
            case 'N':
                printf("%d ", cores);
                break;
            case 'n':
                printf("%s ", buffer.nodename);
                break;
            case 'p':
                printf("%s ", procname);
                break;
            case 'o':
                printf("%s ", os_userland);
                break;
            case 's':
                printf("%s ", buffer.sysname);
                break;
            case 'r':
                printf("%s ", buffer.release);
                break;
            case 'U':
                printf("%s ", uservers);
                break;
            case 'v':
                printf("%s ", buffer.version);
                break;
            case '?':
                printf("\nusage: bname [-%s]\n"
                    "   -A  print all available cores (Online / All)\n"
                    "   -a  Show important information\n"
                    "   -b  Show buildid (Freebsd only)\n"
                    "   -F  Show Neofetch like panel, blocks other flags\n"
                    "   -m  Show Machine architecture\n"
                    "   -N  Print the number of processors (nproc replacement)\n"
                    "   -n  Show network node hostname\n"
                    "   -o  Show userland operating system name\n"
                    "   -p  Show processor model string\n"
                    "   -r  Show kernel release\n"
                    "   -s  Show kernel name\n"
                    "   -U  Show userland version integer. (FreeBSD only)\n"
                    "   -v  Show kernel version string\n", arg);
                break;
            default:
                printf("%s\n", buffer.sysname);
                exit(0);
        }
    }
    printf("\n");
    return 0;
}
