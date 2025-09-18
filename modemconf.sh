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
