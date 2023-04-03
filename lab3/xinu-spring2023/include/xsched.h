#ifndef _XSCHED_H_
#define _XSCHED_H_

#define DYNSCHEDENABLE 1

#include <kernel.h>

struct xsched_tab {
    uint16  xtqexp;     /* time quantum expiration */
    uint16  xslpret;    /* time slice replenishment */
    uint16  xquantum;   /* time quantum length */
};

extern struct xsched_tab xdynprio[6];

#endif /* _XSCHED_H_ */