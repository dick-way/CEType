# ----------------------------
# Makefile Options
# ----------------------------

NAME = CETYPE
ICON = icon.png
DESCRIPTION = "Typing Speed Drill"
COMPRESSED = NO

CFLAGS = -Wall -Wextra -Oz
CXXFLAGS = -Wall -Wextra -Oz

# FONTDIR = $(SRCDIR)/font
# FONT = $(FONTDIR)/monospaced.fnt
# FONT_INC = $(FONTDIR)/monospaced.inc
#
# DEPS = $(FONT_INC)

# ----------------------------

include $(shell cedev-config --makefile)

# ----------------------------

# $(FONT_INC): $(FONT)
# 	$(Q)$(call MKDIR,$(@D))
# 	$(Q)convfont -o carray -f $< -a 1 -b 1 -w bold -c 2 -x 9 -l 0x0B -Z $@