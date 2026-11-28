/*===========================================================================*
 *                              do_set_priority                              *
 *===========================================================================*/
PRIVATE int do_set_priority(m_ptr)
message *m_ptr;
{
    int process_idx = m_ptr->m1_i1;
    int new_class = m_ptr->m1_i2;
    struct proc *rp;
    struct proc *curr;
    struct proc *prev;

    /* check if idx is in allowed range */
    if (!isokprocn(process_idx)) return (E_BAD_PROC);

    /* pointer to process in O(1) */
    rp = proc_addr(process_idx);
    rp->class = new_class;

    /* 
        if user's process is active (on CPU) or in ready queue,
        pop it from the queue, re-insert based on new priority,
        and pick new proc from the queue
    */
    if (rp->p_flags == 0) {
        curr = rdy_head[USER_Q];
        prev = NIL_PROC;

        while (curr != NIL_PROC && curr != rp) {
            prev = curr;
            curr = curr->p_nextready;
        }

        if (curr == rp) {
            /* Case 1: rp was at the head of the queue */
            if (prev == NIL_PROC) {
                rdy_head[USER_Q] = rp->p_nextready;
            } else {
                /* Case 2: rp was in the middle or at the end */
                prev->p_nextready = rp->p_nextready;
            }

            /* Update tail if rp was the last element */
            if (rdy_tail[USER_Q] == rp) {
                rdy_tail[USER_Q] = prev;
            }

            rp->p_nextready = NIL_PROC;
        }

        insert_user_q(rp);
        pick_proc();
    }

    return (OK);
}


do_fork(){
    /*
        child inherits class after a parent
    */
    rpc->class = rpp->class;
}