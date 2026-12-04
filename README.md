EmbedKit - Circular Buffer Implementation

1. Assignment Overview
Ring Buffer is fixed size memory buffer that stores data in FIFO order. When the write position reaches the end of the buffer, it wraps around the beginning.
Ring Buffer Capacity: 8 bytes
Programming Language: C
Libraries Used: stdio.h
                stdint.h

2. Features
a. Initialize the buffer.
b. Write the byte into the buffer.
c. Read the byte from the buffer.
d. Check the number of stored bytes in the buffer.
e. Check whether the buffer is full or empty.
f. No overwriting should be done on existing data.
g. Empty buffer should give read failure.

3. Working
Variables Used:
head -> Points to next write position.
tail -> Points to next read position.
count -> Stores the number of bytes stored in buffer.

When the buffer is full it should fail to write, also when the buffer is empty is should fail to read.

4. Function implemented
ringbuf_init() -> To initialize the buffer.
ringbuf_write(uint8_t data) -> To write the data in the buffer.
ringbuf_read(uint8_t *data) -> To read the data in the buffer.
ringbuf_count() -> To fetch how many total bytes are stored in the buffer.
ringbuf_is_full() -> To check the buffer is full or not.
ringbuf_is_empty() -> To check the buffer is empty or not.

return 1 if TRUE or 0 if FALSE

5. Compilation and Execution
To Compile: 
gcc -Wall -std=c99 ringbuf.c -o ringbuf

Run on powershell:
./ringbuf.exe

6. Testing
a. First write bytes from 0x41 to 0x48.
b. Try writing the one more byte 0x99 it fails.
c. Read the first 3 bytes 0x41, 0x42, 0x43.
d. Write more 3 bytes 0x49, 0x4A, 0x4B
e. Read the 8 bytes stored in the buffer.
f. Read the empty buffer it should give error.

These are the steps implemented in the main().

7. Bonus Optimization
Used Bitwise AND (&) instead od modulus(%) operator for circular indexing.
The buffer size must be power of 2 to use this technique.

8. Conclusion
The ring buffer is successfully implemented and tested using C. The implementation demonstrates FIFO data handling, circular indexing, buffer overflow prevention and empty buffer handling.