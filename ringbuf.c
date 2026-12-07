#include<stdio.h>
#include<stdint.h>

#define BUFFER_SIZE 8

// Step 1 : Structure
typedef struct
{
    uint8_t buffer[BUFFER_SIZE];
    uint8_t head;  
    uint8_t tail;
    uint8_t count;
} RingBuffer;

// Step 2 : Initialization Function
void ringbuf_init(RingBuffer *rb) // RingBuffer *rb ---> Access Buffer Structure
{
    rb -> head = 0;
    rb -> tail = 0;
    rb -> count = 0;
}

// Step 3 : Write function
int ringbuf_write(RingBuffer *rb, uint8_t data) // RingBuffer *rb ---> Access Buffer Structure & 
// uint8_t data ---> Byte that we want to store
{
    // Check whether buffer is full
    if(rb -> count == BUFFER_SIZE)
    return -1; // failure to write

    // Store data at head position
    rb -> buffer[rb -> head] = data;
    rb -> head = (rb -> head + 1) % BUFFER_SIZE; // % BUFFER_SIZE ---> brings head back to position 
    // 0 to after position 7

    // Increases stored byte count 
    rb -> count++; // 

    return 0; // successfull Writing 
}

// Step 4 : Read function
int ringbuf_read(RingBuffer *rb, uint8_t *data) // uint8_t ---> pointer where the retrieved 
// byte will be stored  //  uint8_t *data ---> its a pointer
{
    // Check whether buffer is empty
    if(rb -> count == 0)
    return -1; // fail to read

    // Read data from tail position 
     *data = rb -> buffer[rb -> tail]; // Retrieves the byte

     // Move tail to next position
     rb -> tail = (rb -> tail + 1) & (BUFFER_SIZE - 1); 

     // Decrease stored byte count 
     rb -> count--;

     return 0; // Successfull reading
}

/* Note :  rb -> tail = (rb -> tail + 1) & (BUFFER_SIZE - 1); --> [Used Bitwise & instead of %]
Bitwise AND is faster on many MCUs because it avoids division operations, which may be slow or 
unsupported by hardware.
This method works only when BUZZER_SIZE is a power of 2 [2, 4, 8, 16, 32, 64.. etc] because for 
a power of 2 buffer size , BUZZER_SIZE-1 creates a bit mask that correctly wraps the index.
Buffer size   Mask
2              1
4              3
8              7
16             15
32             31
*/
// Step 5 : Count function
uint8_t ringbuf_count(RingBuffer *rb) // Returns how many bytes are currently stored in the buffer.
{
    return rb -> count; 
}

// Step 6 : Check Full function
 uint8_t ringbuf_is_full(RingBuffer *rb) // Checks whether all 8 positions are occupied.
{
    return(rb -> count == BUFFER_SIZE) ; // 1 - Full and 0 - not full
}

// Step 7 : Check Empty function
uint8_t ringbuf_is_empty(RingBuffer *rb) // Checks whether the buffer is contains 0 bytes.
{
    return (rb -> count == 0);   // 1 - Empty and 0 - not empty
} 

int main()
{
    RingBuffer rb;
    uint8_t value; // For read and write function
    uint8_t i;

   uint8_t initial_data[] = { 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48 };
   // Write the 8 bytes one at a time

   uint8_t new_data[] = { 0x49, 0x4A, 0x4B};

   // Step 1 : Initialize buffer
     ringbuf_init(&rb);

    printf("\n -------- Ring Buffer Test Start -----\n"); 

     // Step 2 : write 8 bytes
      for(i = 0; i < BUFFER_SIZE; i++)
      {
        if(ringbuf_write(&rb, initial_data[i]) == 0)
        {
            printf("[WRITE] 0x%02X -> OK (count = %u)", (unsigned int)initial_data[i], 
            (unsigned int)ringbuf_count(&rb));

            if(ringbuf_is_full(&rb))
             printf(" FULL ");

            printf("\n");

        }

        else
         {
            printf("[WRITE] 0x%02X -> FAIL\n", (unsigned int)initial_data[i]);
         }
      }

       
     // Step 3 : Attempt to write when full
      if(ringbuf_write(&rb, 0x99) != 0)
      printf("[WRITE] 0x99 -> FAIL(buffer full)\n");  

      // Step 4 : Read 3 bytes
      for(i = 0; i < 3; i++)
      {
        if(ringbuf_read(&rb, &value) == 0)
        {
            printf("[READ]     -> 0x%02X (count = %u)\n", (unsigned int)value, 
            (unsigned int)ringbuf_count(&rb));
        }

        else 
        {
            printf("[READ] -> FAIL (buffer empty)\n");
        }
      }  



      // Step 5 : Write 3 new bytes
      for(i = 0; i < 3; i++)
      {
        if(ringbuf_write(&rb, new_data[i]) == 0)
        {
            printf("[WRITE] 0x%02X -> OK (count == %u)\n", (unsigned int)new_data[i],
            (unsigned int)ringbuf_count(&rb));
        }


         else 
        {
            printf("[WRITE] 0x%02X -> FAIL (buffer Full)\n", (unsigned int)new_data[i]);
        }  
      }
   
      // Step 6 : Read all remaining 8 bytes
      for(i = 0; i < BUFFER_SIZE; i++)
      {
        if(ringbuf_read(&rb, &value) == 0)
        {
            printf("[READ]     -> 0x%02X (count = %u)", (unsigned int)value, 
            (unsigned int)ringbuf_count(&rb));

            if(ringbuf_is_empty(&rb))
             printf(" EMPTY ");

            printf("\n");
        }
      }


      // Step 7 : Attempt to read from empty buffer
      if(ringbuf_read(&rb, &value) != 0)
      printf("[READ] (empty) -> FAIL (buffer empty)\n");

      printf("\n --------  Test Completed ----------\n"); 

      return 0;

}