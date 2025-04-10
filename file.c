#include "file.h"

void menu(void);
void Print_Display_board(NodePtr Head);
void Print_board(NodePtr Head);
void Load_board(NodePtr *Head);
void Edit_board(NodePtr Head);
void Save_board(NodePtr Head);
void Edit_list(NodePtr Head);
void Free_nodes(NodePtr Head);
void remove_newline(char string[100]); // 更正函数名
void deleteNode(NodePtr *headRef, NodePtr toDelete);
