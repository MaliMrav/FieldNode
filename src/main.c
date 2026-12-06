/*
 * FieldNode firmware entry point.
 *
 * This is intentionally only a project/build scaffold. Hardware initialisation,
 * clock configuration, watchdog policy, sensor scheduling and radio operation
 * will be added in later milestones after the target board and memory layout
 * have been validated.
 */

int main(void)
{
    for (;;) {
        __asm__ volatile ("nop");
    }
}
