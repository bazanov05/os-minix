struct proc{
    /* .... */


    /*
        class sets the priority for the process
        the higher the class, the higher the priority
    */
    int class;
};


#define CLASS_COMPUTE     0
#define CLASS_INTERACTIVE 1
#define CLASS_IO          2