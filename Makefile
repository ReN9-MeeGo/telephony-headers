# make check: every header compiles alone, sizes hold, and the symbols that the consumers
# import from each library are declared (test/symbols.cpp against the original exports).
MADDE   ?= $(HOME)/QtSDK/Madde
TC      ?= $(MADDE)/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-
SYSROOT ?= $(MADDE)/sysroots/harmattan_sysroot_10.2011.34-1_slim
TARGETS ?= $(HOME)/MeeGo/telephony-targets
Q       := $(SYSROOT)/usr/include/qt4
I       := $(SYSROOT)/usr/include
INCLUDES := $(foreach d,dialerui callui contactswidgets contactsvoicemail messagingif commhistory emergencycaller,-Iinclude/$(d)) \
            -I$(Q) -I$(Q)/QtCore -I$(Q)/QtGui -I$(Q)/QtDBus -I$(Q)/QtMobility -I$(Q)/QtContacts -I$(I)/meegotouch
CXXFLAGS := --sysroot=$(SYSROOT) -O2 -fPIC -fvisibility=hidden -Wall -W -Wno-psabi -DM_APPLICATION_NAME=\"check\" $(INCLUDES)
HDRS    := $(wildcard include/*/*.h)

check:
	@mkdir -p build
	@for h in $(HDRS); do echo "#include \"$$h\"" > build/one.cpp; \
	  $(TC)g++ $(CXXFLAGS) -I. -c build/one.cpp -o build/one.o || { echo "FAIL $$h"; exit 1; }; done
	$(TC)g++ $(CXXFLAGS) -c test/symbols.cpp -o build/symbols.o
	python3 test/checksyms.py $(TC) $(TARGETS) build/symbols.o

.PHONY: check
