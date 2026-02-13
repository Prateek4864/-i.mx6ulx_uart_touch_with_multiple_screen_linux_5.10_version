/*

//For Host Laptop 

source ~/mys-6ulx-sdk/environment-setup-cortexa7t2hf-neon-poky-linux-gnueabi
$CC --version

make
make clean 
make

scp hmi_app root@192.168.2.xxx:/home/root/


//For SOM Board

dd if=/dev/zero of=/dev/fb0 bs=1024 count=4096 2>/dev/null
chmod +x /home/root/hmi_app 
/home/root/hmi_app 

//these cmd though i check the RAM Memory And CPU Load
while true; do
    clear
    echo "=== $(date) ==="
    echo "RAM: $(free -m | grep Mem | awk '{print $3}')MB used"
    echo "Storage: $(df -h / | tail -1 | awk '{print $5}') full"
    echo "CPU Load: $(cat /proc/loadavg | awk '{print $1}')"
    sleep 2
done


//run the code on SDcard 
scp /path/to/local/file.txt root@192.168.2.xxx:/run/media/mmcblk0p1/

chmod +x /run/media/mmcblk0p1/touch_display_app

/run/media/mmcblk0p1/touch_display_app

/* root@mys-6ul:~# /run/media/mmcblk0p1/touch_display_app 
*/


source ~/mys-6ulx-sdk/environment-setup-cortexa7t2hf-neon-poky-linux-gnueabi
 $CC --version

source /opt/myir-imx-fb/4.1.15-2.0.1/environment-setup-cortexa7hf-neon-poky-linux-gnueabi 
$CC --version