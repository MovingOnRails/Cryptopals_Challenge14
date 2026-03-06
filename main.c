#include <stdbool.h>
#include <string.h>

#include "../Challenge10/aes.c"

unsigned char* oracle(unsigned char* message, int* ciphertextLength){
    // TODO AES ECB Encryption of the message string
    return NULL;
}

bool findRepeatedPattern(unsigned char* ciphertext, int ciphertextLength){
    // TODO find for 16 consecutive bytes that they're equal one by one
}

int main(){

    int i=16;
    bool repeatedPatterFound = false;
    while(!repeatedPatterFound){
        unsigned char* craftedMessage = calloc(i,1);
        memset(craftedMessage,'A',i);
        int ciphertextLength=0;
        unsigned char* ciphertext = oracle(craftedMessage, &ciphertextLength);
        repeatedPatterFound = findRepeatedPattern(ciphertext, ciphertextLength);
        i++;
    }

    return 0;
}