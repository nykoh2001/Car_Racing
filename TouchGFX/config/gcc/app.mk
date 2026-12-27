# Copyright (c) 2018(-2023) STMicroelectronics.
# All rights reserved.
#
# This file is part of the TouchGFX 4.22.1 distribution.
#
# This software is licensed under terms that can be found in the LICENSE file in
# the root directory of this software component.
# If no LICENSE file comes with this software, it is provided AS-IS.
#
###############################################################################/
# Relative location of the TouchGFX framework from root of application
touchgfx_path := ../Middlewares/ST/touchgfx

# Optional additional compiler flags
user_cflags := -DUSE_BPP=16 -DHAL_ADC_MODULE_ENABLED -DHAL_UART_MODULE_ENABLED

# Location of the TouchGFX Environment
touchgfx_env := ../../../../../TouchGFX/4.22.1/env
