if [ -z "$(lsblk /dev/sda | tail -n 1 | awk '{print $4}' | grep G)" ]; then
    echo "Please insert an SD card into the SD card reader."
    exit 1
fi

echo "Building kernel8.img..."
make clean > /dev/null
make > /dev/null

if [ ! -f kernel8.img ]; then
    echo "Error: kernel8.img not found."
    exit 1
fi

if [ -w /dev/sda ]; then
    echo "Formatting /dev/sda..."
    sudo umount /dev/sda
    sudo mkfs -t vfat -I /dev/sda
fi

echo "Copying kernel8.img to /dev/sda..."
sudo mount /dev/sda /mnt
sudo rm -rf /mnt/*
sudo cp kernel8.img /mnt
sudo cp -r boot/* /mnt
sudo umount /dev/sda