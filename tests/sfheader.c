/*
 * Prints the peak amplitudes stored in a sound file header, to check that
 * the header is laid out as the 32-bit programs wrote it. Run by check.sh.
 */
#include <stdio.h>
#include <sfheader.h>

main()
{
	SFHEADER sfh;

	if (fread((char *) &sfh, sizeof(sfh), 1, stdin) != 1)
		exit(1);
	printsf(&sfh);
	exit(0);
}
