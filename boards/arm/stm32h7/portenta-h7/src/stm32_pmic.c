/****************************************************************************
 * boards/arm/stm32h7/portenta-h7/src/stm32_pmic.c
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <errno.h>
#include <sys/param.h>
#include <nuttx/debug.h>

#include <nuttx/i2c/i2c_master.h>

#include "stm32_i2c.h"
#include "portenta-h7.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define PF1550_I2CBUS      1
#define PF1550_ADDR        0x08
#define PF1550_FREQUENCY   100000

/****************************************************************************
 * Private Data
 ****************************************************************************/

/* The rail setup of the Arduino core, register and value */

static const uint8_t g_pf1550_init[][2] =
{
  { 0x42, 0x01 },  /* 3.1 V rail fixup */
  { 0x52, 0x09 },  /* LDO3 1.2 V */
  { 0x53, 0x0f },
  { 0x3b, 0x0f },  /* SW2 3.3 V */
  { 0x35, 0x0f },  /* SW1 3.0 V */
};

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: stm32_pmic_initialize
 *
 * Description:
 *   Set the PF1550 PMIC rails as the Arduino core does.
 *
 ****************************************************************************/

int stm32_pmic_initialize(void)
{
  FAR struct i2c_master_s *i2c;
  struct i2c_msg_s msg;
  int ret = OK;
  int i;

  i2c = stm32_i2cbus_initialize(PF1550_I2CBUS);
  if (i2c == NULL)
    {
      return -ENODEV;
    }

  for (i = 0; i < nitems(g_pf1550_init); i++)
    {
      msg.frequency = PF1550_FREQUENCY;
      msg.addr      = PF1550_ADDR;
      msg.flags     = 0;
      msg.buffer    = (FAR uint8_t *)g_pf1550_init[i];
      msg.length    = 2;

      ret = I2C_TRANSFER(i2c, &msg, 1);
      if (ret < 0)
        {
          break;
        }
    }

  stm32_i2cbus_uninitialize(i2c);
  return ret;
}
