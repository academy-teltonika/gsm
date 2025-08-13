git clone git://sigrok.org/libserialport
cd libserialport
make clean
./autogen.sh
./configure --host arm-unknown-linux CC=/home/studentas/Projects/crosstool/x-tools/armv7a-unknown-linux-musleabihf/bin/armv7a-unknown-linux-musleabihf-gcc
make
cd ..
