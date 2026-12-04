/*
 * Raw ADC capture through adc_snapshot (hub port 2, 0x44000000).
 * Arms the capture, waits for it, writes 16384 int16 samples (little endian)
 * to stdout. Reads word by word: no memcpy from the device.
 *
 *   adc-snap > snap.raw
 */

#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

int main(void)
{
  int fd, i;
  volatile uint32_t *snap;
  static uint32_t buf[8192];

  if((fd = open("/dev/mem", O_RDWR | O_SYNC)) < 0)
  {
    perror("open /dev/mem");
    return 1;
  }

  snap = mmap(NULL, 0x10000, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x44000000);
  if(snap == MAP_FAILED)
  {
    perror("mmap");
    return 1;
  }

  snap[0] = 1;
  for(i = 0; snap[0] & 1; ++i)
  {
    if(i > 1000000)
    {
      fprintf(stderr, "capture did not finish\n");
      return 1;
    }
  }

  for(i = 0; i < 8192; ++i) buf[i] = snap[8192 + i];

  if(fwrite(buf, 4, 8192, stdout) != 8192)
  {
    perror("fwrite");
    return 1;
  }

  return 0;
}
