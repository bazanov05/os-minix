PUBLIC void main()
{
    
    /* Clear the process table.
       Set up mappings for proc_addr() and proc_number() macros.
    */
    for (rp = BEG_PROC_ADDR, t = -NR_TASKS; rp < END_PROC_ADDR; ++rp, ++t) {
        rp->p_nr = t;           /* proc number from ptr */
        (pproc_addr + NR_TASKS)[t] = rp;        /* proc ptr from number */

        /* for every new proces set class to interactive to ensure RR */
        rp->class = CLASS_INTERACTIVE;
    }
}