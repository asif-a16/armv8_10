echo "Building kernel8.img..."
make clean > /dev/null
make > /dev/null
if [ -w /dev/sda ]; then
    echo "Formatting /dev/sda..."
    sudo umount /dev/sda
    sudo mkfs -t vfat -I /dev/sda
fi
echo "Copying kernel8.img to /dev/sda..."
sudo mount /dev/sda /mnt
sudo rm -rf /mnt/*
sudo cp kernel8.img /mnt
sudo cp boot/bootcode.bin /mnt
sudo cp boot/start.elf /mnt
sudo umount /dev/sda