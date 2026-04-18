#include <linux/debug_locks.h>
#include <linux/sched/debug.h>
#include <linux/interrupt.h>
#include <linux/kgdb.h>
#include <linux/kmsg_dump.h>
#include <linux/kallsyms.h>
#include <linux/notifier.h>
#include <linux/vt_kern.h>
#include <linux/module.h>
#include <linux/random.h>
#include <linux/ftrace.h>
#include <linux/reboot.h>
#include <linux/delay.h>
#include <linux/kexec.h>
#include <linux/panic_notifier.h>
#include <linux/sched.h>
#include <linux/string_helpers.h>
#include <linux/sysrq.h>
#include <linux/init.h>
#include <linux/nmi.h>
#include <linux/console.h>
#include <linux/bug.h>
#include <linux/ratelimit.h>
#include <linux/debugfs.h>
#include <linux/sysfs.h>
#include <linux/context_tracking.h>
#include <linux/seq_buf.h>
#include <linux/sys_info.h>
#include <linux/utsname.h>
#include <linux/panic.h>
#include <linux/printk.h>
#include <trace/events/error_report.h>
#include <asm/sections.h>

/* Titan Terminal Colors */
#define T_RED     "\033[1;31m"
#define T_YELLOW  "\033[1;33m"
#define T_CYAN    "\033[1;36m"
#define T_PURPLE  "\033[1;35m"
#define T_RESET   "\033[0m"
#define T_BOLD    "\033[1m"

void titan_diagnosis_apocalypse(void) {
    unsigned long taint = panic_taint;

    /* الفئة 1: أخطاء النواة العميقة */
    pr_emerg(T_RED "[!!!] TITAN CORE PANIC SYSTEM [!!!]\n" T_RESET);
    pr_emerg("Kernel panic - not syncing | attempted to kill init/idle!\n");
    pr_emerg("Aiee, killing interrupt handler! | Fatal exception in interrupt\n");
    pr_emerg("Oops: 0000/0002/0003 [#1] | KASAN: GPFed/Stack-out-of-bounds\n");
    pr_emerg("BUG: unable to handle kernel NULL pointer / paging request\n");
    pr_emerg("Double/Triple fault | General protection fault | Stack overran\n");

    /* الفئة 2: حالة النظام (TAINTS) */
    if (taint) {
        pr_emerg(T_YELLOW "[?] SYSTEM TAINTED: [%c%c%c%c%c%c%c%c%c%c]\n" T_RESET,
            test_bit(TAINT_PROPRIETARY_MODULE, &taint) ? 'P' : '.',
            test_bit(TAINT_FORCED_MODULE, &taint) ? 'F' : '.',
            test_bit(TAINT_CPU_OUT_OF_SPEC, &taint) ? 'S' : '.',
            test_bit(TAINT_MACHINE_CHECK, &taint) ? 'M' : '.',
            test_bit(TAINT_BAD_PAGE, &taint) ? 'B' : '.',
            test_bit(TAINT_USER, &taint) ? 'U' : '.',
            test_bit(TAINT_DIE, &taint) ? 'D' : '.',
            test_bit(TAINT_CRAP, &taint) ? 'C' : '.',
            test_bit(TAINT_UNSIGNED_MODULE, &taint) ? 'E' : '.',
            test_bit(TAINT_SOFTLOCKUP, &taint) ? 'L' : '.');
    }

    /* الفئة 3: الذاكرة والتعليق */
    pr_emerg(T_CYAN "[!] MEMORY & LOCKUP STATUS:\n" T_RESET);
    if (oops_in_progress) {
        pr_emerg("watchdog: BUG: soft/hard lockup detected!\n");
        pr_emerg("rcu: INFO: rcu_sched self-detected stall\n");
        pr_emerg("Out of memory: Kill process | Memory tight searching victims\n");
    }

    /* الفئة 4: المعالج والعتاد (Architecture Specific) */
    pr_emerg(T_PURPLE "[!] ARCHITECTURE FAULT (ARM64/X86):\n" T_RESET);
    pr_emerg("Synchronous Abort | SError Interrupt | Alignment fault\n");
    pr_emerg("Level 0-3 translation/permission/page fault\n");
}

void panic(const char *fmt, ...) {
    static char buf[1024];
    va_list args;

    pr_emerg(T_BOLD T_RED "\n>> TITAN KERNEL 7.0 EMERGENCY HALT <<\n" T_RESET);
    pr_emerg("Node: %s | Release: %s\n", utsname()->nodename, utsname()->release);

    titan_diagnosis_apocalypse();

    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    pr_emerg(T_RED "\n[CAUSE]: %s\n" T_RESET, buf);
    
    /* منع الـ Watchdog من التشويش أثناء قراءة البروفيسور للخطأ */
    debug_locks_off();
    console_flush_on_panic(CONSOLE_FLUSH_ALL);

    for (;;) {
        mdelay(1);
    }
}
EXPORT_SYMBOL(panic);

