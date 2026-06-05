#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<string.h>

// completed : 51 - 54, 55, 56, 57, 58, 59, 60, 62, 68, 
int _strlen(const char *str){
    uint8_t count = 0;
    
    for(uint8_t i = 0 ; str[i] != '\0'; i++) {count++;}

    return count;
}

char firstNonRepeatingChar(char *str){

    char hash[256] = {0};

    if(strlen(str) == 0){
        return '-';
    }

    for(int i = 0; str[i] != '\0'; i++){
        printf("%d ",(int)str[i] );
        hash[(uint8_t)str[i]]++;
    }

    for(int i = 0; str[i] != '\0'; i++){
        if(hash[(uint8_t)str[i]] == 1){
            return str[i];
        }
    }
}

void remove_spaces(char *str){
    int read = 0, write = 0;
    
    for(; str[read] != '\0'; read++){
        // if the current char is not space then replace write's data with read and inc write
        if(str[read] != ' '){
            str[write] = str[read];
            write++;
        }
    }
    
    str[write] = '\0';

}

void reverse(char *str){
    
    for(uint8_t i = 0, j = strlen(str) - 1; i < j; i++, j--){
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}


int main(){

    char *str = "Something";
    printf("String length of '%s' is %d\n", str, _strlen(str));

    // printf("%c, %d", 'A', 'A');

    // 
    printf("First non repeating char is : %c\n", firstNonRepeatingChar("Hello, world! h"));

    char str2[] = "H E LLO";
    remove_spaces(str2);
    printf("String after removing spaces : %s\n", str2);

    // reverse
    char str3[] = "Yash";
    reverse(str3);
    printf("String after reverse is %s\n", str3);

    char str4[100] = "Something";
    str4[0] = "M";
    printf("Modified String is %s\n", str4);

    return 0;
}