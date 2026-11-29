/* Build the bundled socket source in the Arduino core so it takes precedence
 * over sockets.o in the prebuilt SDK archive. */
#include "../../system/component/common/network/lwip/lwip_v2.0.2/src/api/sockets.c"
