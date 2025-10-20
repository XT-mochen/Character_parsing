/*===============================================
*   文件名称：string_parsing.c
*   创 建 者：明杰
*   创建日期：2025年10月20日
*   描    述：
================================================*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 100
typedef struct node{
    int num;
    char *Substr;
}node;
typedef struct stack{
    int top;
    node data[MAX];
}stack;

void stk_init(stack *stk)
{
    for(int i =  0; i < MAX; i++)
    {
        stk->data[i].Substr = NULL;
        stk->data[i].num = 0;
    }
    stk->top = -1;
}

char* append_char(char *str, char c)
{
    if(str)
    {
        int str_len = strlen(str);
        str = (char *)realloc(str , str_len + 2);
        str[str_len] = c;
        str[str_len + 1] = '\0';
    }else{
        int str_len = 2;
        str = (char *)malloc(str_len);
        str[0] = c;
        str[1] = '\0';
    }
    return str;
}

char * repeat_str(char *str, int num)
{
    if(str == NULL)
        return NULL;
    int str_len = strlen(str);
    int str_repeat_len = str_len * num;
    char * rstr = (char *)malloc(str_repeat_len + 1);
    for(int i = 0; i < num; i++)
    {
        memcpy(rstr+(i * str_len), str, str_len);
    }
    rstr[str_repeat_len] = '\0';
    return rstr;
}

char *result(const char *S)
{
    int num = 0;
    stack stk;
    stk_init(&stk);
    
    for(char *p = S; *p; p++)
    {
        char ch = *p;
        if(isdigit(ch)){
            num =num * 10 +  (ch - '0');
        }else if(ch == '['){
            stk.top++;
            stk.data[stk.top].num = num;
            stk.data[stk.top].Substr = NULL;
            num = 0;
        }else if(ch == ']')
        {
           char *temp_str = repeat_str(stk.data[stk.top].Substr,stk.data[stk.top].num);
           free(stk.data[stk.top].Substr);
           stk.top --;
           if(stk.top >= 0)
           {
                char *new_str = malloc(strlen(stk.data[stk.top].Substr) + strlen(temp_str) + 1);
                strcpy(new_str, stk.data[stk.top].Substr);
                strcat(new_str, temp_str);
                free(stk.data[stk.top].Substr);
                stk.data[stk.top].Substr = new_str;
                free(temp_str);
           }else{
                stk.data[0].Substr = temp_str;
                stk.top = 0;
           }
        }else{
            if(stk.top == -1)
            {
                stk.top++;
                stk.data[stk.top].num = 1;
                stk.data[stk.top].Substr = NULL;
            }
            stk.data[stk.top].Substr = append_char(stk.data[stk.top].Substr, ch);
        }
    }
    return stk.data[0].Substr;
}

int main(int argc, char *argv[])
{ 
    const char *S = "3[a2[c]]";
    //printf("%s\n",append_char(Str,'b'));
    //printf("%s\n",repeat_str(Str,3));
    char *out = result(S); 
    printf("%s\n",out);
    free(out);
    return 0;
} 
