#ifndef _COM_ERR_H
#define _COM_ERR_H

typedef long errcode_t;

void com_err (const char *, long, const char *, ...);
extern char const *error_message(long);

#endif /* _COM_ERR_H */
