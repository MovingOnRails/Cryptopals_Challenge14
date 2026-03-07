#include <stdbool.h>
#include <string.h>

#include "../Challenge10/aes.c"
#include "../Challenge12/base64.c"

unsigned char key[16] = "YELLOW SUBMARINE";

unsigned char* oracle(unsigned char* message, int messageLength, int* ciphertextLength){


    unsigned char prefix[14] = "This is a test";
    int prefixLength = 14;
    unsigned char postMessageBase64[185] = "Um9sbGluJyBpbiBteSA1LjAKV2l0aCBteSByYWctdG9wIGRvd24gc28gbXkgaGFpciBjYW4gYmxvdwpUaGUgZ2lybGllcyBvbiBzdGFuZGJ5IHdhdmluZyBqdXN0IHRvIHNheSBoaQpEaWQgeW91IHN0b3A/IE5vLCBJIGp1c3QgZHJvdmUgYnkK\0";

    int postMessageLength = getRawByteLengthFromBase64String(postMessageBase64);
    unsigned char* totalMessage = malloc(prefixLength+messageLength+postMessageLength);

    unsigned char* postMessage = convertBase64ToRawBytes(postMessageBase64);


    memcpy(totalMessage, prefix, prefixLength);
    memcpy(totalMessage+prefixLength, message, messageLength);
    memcpy(totalMessage+prefixLength+messageLength, postMessage, postMessageLength);

    unsigned char* result = aes_ecb_encrypt(totalMessage, prefixLength+messageLength+postMessageLength,key);

    *ciphertextLength = getCiphertextLengthAES128(prefixLength + messageLength + postMessageLength);

    return result;
}
bool findRepeatedPattern(unsigned char* ciphertext, int ciphertextLength){
    // TODO find for 16 consecutive bytes that they're equal one by one
    for(int i=0;i<ciphertextLength-32;i++){
        if(memcmp(ciphertext+i,ciphertext+i+16,16) == 0){
            return true;
        }
    }
    return false;
}

int findLastRepeatedPatternStartIndex(unsigned char* ciphertext, int ciphertextLength){
    for(int i=0;i<ciphertextLength-32;i++){
        if(memcmp(ciphertext+i,ciphertext+i+16,16) == 0){
            return i+16;
        }
    }
    return -1;
}

int BLOCK_SIZE = 16;

int main(){

    int resultLength = 0;
    unsigned char* encrypted = oracle("",0,&resultLength);
    unsigned char* decrypted = aes_ecb_decrypt(encrypted,resultLength,key);
    for(int i=0;i<resultLength;i++){
        printf("%c",decrypted[i]);
    }
    printf("\n");
    /*int i=16;
    bool repeatedPatterFound = false;
    int lastRepeatedPatternStartIndex = -1;
    int ciphertextLength = -1;
    while(!repeatedPatterFound){
        unsigned char* craftedMessage = calloc(i,1);
        memset(craftedMessage,'A',i);
        unsigned char* ciphertext = oracle(craftedMessage, &ciphertextLength);
        repeatedPatterFound = findRepeatedPattern(ciphertext, ciphertextLength);
        lastRepeatedPatternStartIndex = findLastRepeatedPatternStartIndex(ciphertext, ciphertextLength);
        i++;
    }
    int startPostMessage = (lastRepeatedPatternStartIndex+16);
    int postMessageLength = ciphertextLength - startPostMessage;*/
    //int ciphertextStartMessageAndPostMessageLength = -1;
    //unsigned char* ciphertextStartMessageAndPostMessage = oracle("",&ciphertextStartMessageAndPostMessageLength);
    //int startMessageLength = ciphertextStartMessageAndPostMessageLength - postMessageLength;
    /*int recoveredCount = 0;
    unsigned char* recovered = calloc(postMessageLength+1,1);
    unsigned char dict[256][BLOCK_SIZE];
    while(recoveredCount < postMessageLength){
        unsigned char* dictIn = calloc(lastRepeatedPatternStartIndex+16,1);
        memset(dictIn,'A',lastRepeatedPatternStartIndex);
        // TODO this pointer arithemtic is wrong
        if(recoveredCount<16){
            // dictIn+='A'x(BLOCK_SIZE-recoveredCount-1)+'recovered'x recoveredCount;
            memset(dictIn+lastRepeatedPatternStartIndex,'A',BLOCK_SIZE-recoveredCount-1);
            memcpy(dictIn+lastRepeatedPatternStartIndex+(BLOCK_SIZE - recoveredCount),recovered,recoveredCount);
        } else {
            //dictIn+='recovered' x recoveredCount
            memcpy(dictIn+lastRepeatedPatternStartIndex,recovered,recoveredCount);
            
        }

        for(unsigned char j=0;j<256;j++){
            dictIn[BLOCK_SIZE-1]=j;
            int dictOutLength = -1;
            unsigned char* dictOut = oracle(dictIn,&dictOutLength);
            memcpy(dict[j],dictOut+lastRepeatedPatternStartIndex,BLOCK_SIZE);
        }
        unsigned char* challenge = calloc(BLOCK_SIZE,1);
        memcpy(challenge,dictIn,15);

        int responseLength = -1;
        unsigned char* response = oracle(challenge, &response);
        unsigned char byteFound = 0;

        for(int c=0;c<256;c++){
            if(blocksEqual(dict[c],response+lastRepeatedPatternStartIndex)){
                byteFound = c;
                break;
            }
        }
        recovered[recoveredCount] = byteFound;
        recoveredCount++;
    }
*/

    return 0;
}