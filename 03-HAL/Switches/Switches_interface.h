/*
 * Switches_interface.h
 *
 *  Created on: Feb 1, 2023
 *      Author: abdulatif.hegazy
 */
#include "../06-Switches/Switches_config.h"
#include "../06-Switches/Switches_private.h"
#include "../../02-SERVICES/SWT/SWTIMER_interface.h"

#ifndef APPLICATION_07_SWITCHES_SWITCHES_INTERFACE_H_
#define APPLICATION_07_SWITCHES_SWITCHES_INTERFACE_H_
SWTIMER_Type InstTestProcessTimer;
unsigned char CheckPassSwitch(void);

unsigned char CheckFailSwitch(void);

void ProcessSwitchsTest(void);

#endif /* 01_APPLICATION_07_SWITCHES_SWITCHES_INTERFACE_H_ */
