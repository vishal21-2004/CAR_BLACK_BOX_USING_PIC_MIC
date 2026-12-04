
#ifndef MENU_H
#define MENU_H

#define MENU_STAY       0
#define MENU_VIEW_LOG   1
#define MENU_CLEAR_LOG  2
#define MENU_DOWNLOAD   3
#define MENU_SET_TIME   4
#define MENU_PASSWORD   5
#define MENU_BACK       6

void init_menu(void);
unsigned char menu(unsigned char key);



#endif
