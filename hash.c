#include <stdio.h>
#include <stdint.h> // uint32 lib


uint32_t djb2_hash(const char *str) {
    // const prevents string from being changed
    
    uint32_t returnHash = 677; // 4294967295 is max for uint32
    int c;
    
    while((c = *str++)) { // loops while c from the next char in the string isn't false
        returnHash = ((returnHash << 5) + returnHash) + (uint32_t)c;
        // increments by bitwise left shift 5 (mult by 33) then adds char position in uint32
        // bitwise increases speed because no multiplication
        
        // some bernstein guy said 33 was good soooo...
    }
    
    return returnHash;
    
}

uint32_t FNV1a_hash(const char *str) {
    // constants for 32 bit
    uint32_t hash = 2166136261U;
    uint32_t fnv_prime = 16777619U;
    
    unsigned char *ptr = (unsigned char *)str;
    
    while(*ptr) {
        hash ^= *ptr;          // XOR the bottom with the byte
        hash *= fnv_prime;     // Multiply by the FNV prime
        ptr++;
    }
    
    return hash;
    }

int hashType() {
    int retVal;
    printf("Choose a hash type:\n[1] djb2\n[2] FNV-1a\n> ");
    scanf("%1d", &retVal);
    return retVal;
}

int main()
{
    int chosenHash = hashType();
    char str[10];
    
    printf("Input Key: ");
    scanf("%10s",str);
    // fgets(str,10,stdin); // fgets(destination,length,source)
    // printf("Your key is: %s\n", str);
    
    if (chosenHash == 1) {
        uint32_t hash = djb2_hash(str);
        printf("Returned djb2_hash: %u",hash);
    } else if (chosenHash == 2) {
        uint32_t hash = FNV1a_hash(str);
        printf("Returned FNV1a_hash: %u",hash);
    }
    
    return 0;
}
