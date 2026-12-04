#ifndef LOGIN_H
#define LOGIN_H

unsigned char login(unsigned char key);
void init_login(void);

void display_login(void);
void password_entry(unsigned char key);
unsigned char verify_password(void);
void user_blocked(void);

#endif