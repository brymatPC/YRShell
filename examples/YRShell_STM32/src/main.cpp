#include <CircularQ.h>
#include <BufferedSerial.h>
#include <DebugLog.h>
#include <Sliceable.h>

CircularQ<char, 256>       m_serial1Inq;
CircularQ<char, 256>      m_serial1Outq;
DebugLog dlog;

int main(void) {

   Sliceable::sliceAll();

   return 0; 
}