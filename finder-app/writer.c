#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <errno.h>
#include <string.h>


int main(int argc, char *argv[])
{
    FILE *file = NULL;

    /*
     * Setup syslog
     */
    openlog(NULL, 0, LOG_USER);


    /*
     * Check arguments
     */
    if (argc != 3)
    {
        syslog(LOG_ERR,
               "Invalid number of arguments: %d",
               argc);

        closelog();
        return 1;
    }


    char *writefile = argv[1];
    char *writestr = argv[2];


    /*
     * Log write operation
     */
    syslog(LOG_DEBUG,
           "Writing to %s",
           writefile);



    /*
     * Open file
     */
    file = fopen(writefile, "w");

    if (file == NULL)
    {
        syslog(LOG_ERR,
               "Error opening file %s: %s",
               writefile,
               strerror(errno));

        closelog();
        return 1;
    }



    /*
     * Write string
     */
    if (fputs(writestr, file) == EOF)
    {
        syslog(LOG_ERR,
               "Error writing to file %s",
               writefile);

        fclose(file);
        closelog();

        return 1;
    }



    /*
     * Close file
     */
    if (fclose(file) != 0)
    {
        syslog(LOG_ERR,
               "Error closing file %s",
               writefile);

        closelog();

        return 1;
    }


    closelog();

    return 0;
}
