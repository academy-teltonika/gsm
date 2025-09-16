/etc/init.d/gsmd stop

case $1 in
1)
  export LD_LIBRARY_PATH=/usr/local/home/root
;;
2)
  export LD_LIBRARY_PATH=/root
;;
3)
  echo "Invalid."
;;
esac

echo ATE0 > /dev/ttyUSB3
cat /dev/ttyUSB3 > /dev/null
