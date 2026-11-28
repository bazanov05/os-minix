_PROTOTYPE( void insert_user_q, (struct proc *rp) );


PUBLIC insert_user_q(rp)
struct proc *rp;
{
    struct proc *prev;
    struct proc *curr;

    /*
        if queue is empty:
        ready process becomes head and tail
        and his next process is null
    */
    if (rdy_head[USER_Q] == NIL_PROC) {
        rdy_head[USER_Q] = rp;
        rdy_tail[USER_Q] = rp;
        rp->p_nextready = NIL_PROC;
        return;
    }

    /*
        if head has lower priority than ready process
        ready becomes head
    */
    if (rdy_head[USER_Q]->class < rp->class) {
        rp->p_nextready = rdy_head[USER_Q];
        rdy_head[USER_Q] = rp;
        return;
    }
    
    /*
        otherwise we are looking for the first smaller pri that ready's one
    */
    prev = rdy_head[USER_Q];
    curr = rdy_head[USER_Q]->p_nextready;

    while (curr != NIL_PROC) {
        if (curr->class < rp->class) {
            prev->p_nextready = rp;
            rp->p_nextready = curr;
            return;
        }
        prev = curr;
        curr = curr->p_nextready;
    }

    /* 
        we have reached the end of a queue 
        this means ready process has the lowest priority
    */
    prev->p_nextready = rp;
    rp->p_nextready = NIL_PROC;
    rdy_tail[USER_Q] = rp;
}


PRIVATE void sched()
{   
    struct proc *curr;
    struct proc *head;

    /*
        if queue is empty or 
        it's head is I/O process or
        it's heas is Compute process or
        it is the only process in user's queue
        do not preempt a process from the CPU
    */
    if(rdy_head[USER_Q] == NIL_PROC) return;
    if(rdy_head[USER_Q] -> class == CLASS_COMPUTE || rdy_head[USER_Q] -> class == CLASS_IO) return;
    if(rdy_head[USER_Q] == rdy_tail[USER_Q]) return ;

    /*
        otherwise it is an interactive process which has RR
        add it to the end of it's queue and pick new process
    */
    head = rdy_head[USER_Q];
    rdy_head[USER_Q] = head->p_nextready;
    head->p_nextready = NIL_PROC;

    insert_user_q(head);
    pick_proc();
}