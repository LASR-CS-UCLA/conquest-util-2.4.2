#ifndef _ERROR_TABLE_H
#define _ERROR_TABLE_H

#define	ERRCODE_RANGE	8	/* # of bits to shift table number */
#define	BITS_PER_CHAR	6	/* # bits to shift per character in name */

extern const char *error_table_name(errcode_t num);

#endif /* _ERROR_TABLE_H */
