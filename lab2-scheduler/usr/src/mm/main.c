PUBLIC int do_set_priority()
{
    int process_pid = mm_in.m1_i1;
    int class =  mm_in.m1_i2;
    int idx = -1;
    int i;
    message m;  /* new message for kernel with index and priority */

    /* 
        Invalid argument:
        user cannot set priority to MM/FS processes
        class should be in range [0, 2]
    */
    if (process_pid <= 0 || class < 0 || class > 2){
        return (EINVAL);
    }

    for(i = 0; i < NR_PROCS; i++){
        if ((mproc[i].mp_flags & IN_USE) && mproc[i].mp_pid == process_pid){
            idx = i;
            break;
        }
    }

    /* No such process with given PID */
    if(idx == -1){
        return (ESRCH);
    }

    /* MM = 0, FS = 1 */
    if (idx <= 1) {
        return (EPERM);
    }

    m.m1_i1 = idx;       /* kernel recieve index, not PID */
    m.m1_i2 = class;

    return (_taskcall(SYSTASK, SYS_SET_PRIORITY, &m));
}