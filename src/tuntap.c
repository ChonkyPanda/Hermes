#include <errno.h>
#include <unistd.h>         // close()
#include <fcntl.h>          // open()
#include <sys/ioctl.h>      // ioctl()
#include <linux/if.h>       // struct ifreq
#include <linux/if_tun.h>   // TUNSETIFF, IFF_TUN, IFF_TAP

int tun_alloc(char *dev)
{
    // interface request
    struct ifreq ifr;

    // file descriptor
    int fd, err;

    if (( fd = open("/dev/net/tun", O_RDWR)) < 0 ) {
        print_error("Cannot open TUN/TAP device, at /dev/net/tap");
        exit(1);
    }

    CLEAR(ifr);

    // Feature          IFF_TUN (TUN interface)             |   IFF_TAP (TAP interface)

    // Layer            Network Layer (Layer 3)             |   Data Link Layer (Layer 2)

    // Packet Type      IP packets                          |   Ethernet frames (with MAC addresses)

    // Usage            Used with routing protocols;        |   Can be used to create a user-space network bridge
                     // creates a point-to-point link  

    /* Flags: IFF_TUN   - TUN device (no Ethernet headers)
    *         IFF_TAP   - TAP device
    *         IFF_NO_PI - Do not provide packet information
    */

    ifr.ifr_flags = IFF_TAP | IFF_NO_PI;

    if (*dev) {
        strncpy(ifr.ifr_name, dev, IFNAMSIZ);
    }

    // create interface, attach it to fd
    if ((err = ioctl(fd, TUNSETIFF, (void *) &ifr)) < 0 ) {
        print_error("ERR: Could not ioctl tun: %s\n", strerror(errno));
        close(fd);
        return err;
    }

    strcpy(dev, ifr.ifr_name);
    return fd;
}
                      

