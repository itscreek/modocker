# modocker
Modest Docker, small container service.

## Build
```
make
```

## Run
```
sudo ./build/modocker run --rootfs ROOT_DIR_OF_CONTAINER --cmd COMMAND_TO_EXECUTE
```

## How to prepare a rootfs directory
Before using modocker, you first have to prepare a container rootfs directory.

### Using busybox (simple and small)
1. Create a rootfs directory.
```
mkdir -p containers/busybox-rootfs
cd containers/busybox-rootfs
```

2. Create directories `./bin` `./proc`.
```
mkdir bin proc
```

3. Copy `busybox` and Link `./bin/sh`.
```
cp /usr/bin/busybox ./bin
ln -s busybox ./bin/sh
```

4. Now, you can run the busybox container.
```
cd $PROJECT_DIR
sudo ./build/modocker run --rootfs containers/busybox-rootfs --cmd /bin/sh
```

### Using docker image
1. Create a rootfs directory.
```
mkdir -p containers/busybox-rootfs
cd containers/docker-image-rootfs
```

2. Create a container using docker.
```
docker create IMAGE
```

3. Export the filesystem and extract to the rootfs directory.
```
sudo docker export CONTAINER | tar -C . --numeric-owner -xpf -
```

4. Now, you can run the container.
```
cd $PROJECT_DIR
sudo ./build/modocker run --rootfs containers/docker-image-rootfs --cmd /bin/bash
```