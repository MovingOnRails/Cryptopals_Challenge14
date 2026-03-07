#include <stdbool.h>
#include <string.h>

#include "../Challenge10/aes.c"
#include "../Challenge12/base64.c"

unsigned char key[16] = "YELLOW SUBMARINE";
int BLOCK_SIZE = 16;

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

int differingIndex(unsigned char* a, unsigned char* b, int bufferLength){
    for(int i=0;i<bufferLength;i++){
        if(a[i] != b[i]){
            return i;
        }
    }
    return -1;
}

bool blocksEqual(unsigned char* a, unsigned char* b){
    return memcmp(a, b, BLOCK_SIZE) == 0;
}

int main(){

    unsigned char* craftedMessage1 = calloc(1,sizeof(unsigned char));
    craftedMessage1[0] = 'A';
    unsigned char* craftedMessage2 = calloc(1,sizeof(unsigned char));
    craftedMessage2[0] = 'B';

    int tmp = -1;
    unsigned char* ciphertext1 = oracle(craftedMessage1,1,&tmp);
    unsigned char* ciphertext2 = oracle(craftedMessage2,1,&tmp);
    int previousDifferBlockIndex = differingIndex(ciphertext1, ciphertext2, tmp);
    int currentDifferBlockIndex = previousDifferBlockIndex;

    free(craftedMessage1);
    free(craftedMessage2);
    free(ciphertext1);
    free(ciphertext2);


    int prefixLength = -1;
    for(int i=1;i<=16;i++){
        craftedMessage1 = calloc(i,sizeof(unsigned char));
        memset(craftedMessage1,'A',i);
        craftedMessage2 = calloc(i,sizeof(unsigned char));
        memset(craftedMessage2,'A',i-1);
        craftedMessage2[i] = 'B';

        int tmp = -1;
        unsigned char* ciphertext1 = oracle(craftedMessage1,i,&tmp);
        unsigned char* ciphertext2 = oracle(craftedMessage2,i,&tmp);
        currentDifferBlockIndex = differingIndex(ciphertext1, ciphertext2, tmp);
        if(previousDifferBlockIndex<currentDifferBlockIndex){
            // The +1 because it's an index, and have to convert to length
            prefixLength = currentDifferBlockIndex-i+1;
            break;
        }
        previousDifferBlockIndex = currentDifferBlockIndex;
    }
    int complete = -1;
    for(int c=0;c<16;c++){
        if(((prefixLength + c) % 16) == 0){
            complete = c;
            break;
        }
    }
    int previousEncryptedLength = -1;
    int currentEncryptedLength = -1;
    unsigned char* craftedMessage = calloc(complete,1);
    memset(craftedMessage, 'A', complete);
    unsigned char* encrypted = oracle(craftedMessage, complete, &previousEncryptedLength);
    currentEncryptedLength = previousEncryptedLength;
    free(craftedMessage);
    free(encrypted);

    int postMessageLength = -1;
    for(int i=0;i<=16;i++){
        craftedMessage = calloc(complete+i,1);
        memset(craftedMessage,'A',complete+i);
        encrypted = oracle(craftedMessage,complete+i,&currentEncryptedLength);
        if(currentEncryptedLength>previousEncryptedLength){
            postMessageLength = previousEncryptedLength-prefixLength-complete-i;
            break;
        }
    }

    /*
    int i=32;
    bool repeatedPatterFound = false;
    int lastRepeatedPatternStartIndex = -1;
    int ciphertextLength = -1;
    int dictInLength = -1;
    while(!repeatedPatterFound){
        unsigned char* craftedMessage = calloc(i,1);
        memset(craftedMessage,'A',i);
        //printf("------------------------------------------");
        //printf("i: %d\n",i);
        //unsigned char* ciphertext = oracle(craftedMessage, i, &ciphertextLength);
        //for(int j=0;j<ciphertextLength;j++){
        //    printf("%02x",ciphertext[j]);
        //}
        //printf("\n");
        unsigned char* ciphertext = oracle(craftedMessage, i, &ciphertextLength);
        repeatedPatterFound = findRepeatedPattern(ciphertext, ciphertextLength);
        lastRepeatedPatternStartIndex = findLastRepeatedPatternStartIndex(ciphertext, ciphertextLength);
        i++;
    }
    int startPostMessage = (lastRepeatedPatternStartIndex+16);
    int postMessageLength = ciphertextLength - startPostMessage;

    dictInLength = i-1;

    int ciphertextStartMessageAndPostMessageLength = -1;
    unsigned char* ciphertextStartMessageAndPostMessage = oracle("", 0,&ciphertextStartMessageAndPostMessageLength);
    int startMessageLength = ciphertextStartMessageAndPostMessageLength - postMessageLength;


    int recoveredCount = 0;
    unsigned char* recovered = calloc(postMessageLength+1,1);
    unsigned char dict[256][BLOCK_SIZE];
    while(recoveredCount < postMessageLength){
        unsigned char* dictIn = calloc(dictInLength,1);
        memset(dictIn,'A',lastRepeatedPatternStartIndex);
        // All good till here
        
        // dictIn+='A'x(BLOCK_SIZE-recoveredCount-1)
        // +'recovered'x recoveredCount or 'recovered' x BLOCKSIZE-1;

        int padding = (recoveredCount < BLOCK_SIZE) ? BLOCK_SIZE-recoveredCount-1 : 0;
        memset(dictIn+lastRepeatedPatternStartIndex,'A',padding);

        int knownsToCopy = (recoveredCount < BLOCK_SIZE) ? recoveredCount : BLOCK_SIZE-1;
        if(knownsToCopy > 0){
            memcpy(dictIn+lastRepeatedPatternStartIndex+padding,
                recovered+recoveredCount-knownsToCopy,
                knownsToCopy);
        }

        for(unsigned char j=0;j<256;j++){
            dictIn[BLOCK_SIZE-1]=j;
            int dictOutLength = -1;
            unsigned char* dictOut = oracle(dictIn, dictInLength, &dictOutLength);
            memcpy(dict[j],dictOut+lastRepeatedPatternStartIndex,BLOCK_SIZE);
        }
        unsigned char* challenge = calloc(BLOCK_SIZE,1);
        memcpy(challenge,dictIn+lastRepeatedPatternStartIndex,15);

        int responseLength = -1;
        unsigned char* response = oracle(challenge, BLOCK_SIZE-1, &responseLength);
        unsigned char byteFound = 0;

        for(int c=0;c<256;c++){
            if(blocksEqual(dict[c],response+lastRepeatedPatternStartIndex)){
                byteFound = c;
                break;
            }
        }
        printf("%c",byteFound);
        recovered[recoveredCount] = byteFound;
        recoveredCount++;
    }
    */

    return 0;
}