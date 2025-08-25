#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "spi_bmp180.h"

int main(void)
{
    int fd = open("/dev/spi_bmp180", O_RDWR);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    float temperature, pressure, altitude;
    char student_info[64] = {0};
    struct calib_data calib;

    /* Чтение температуры */
    if (ioctl(fd, SPI_CMD_READ_TEMP, &temperature) < 0) {
        perror("ioctl (read temperature)");
    } else {
        printf("Temperature: %.2f °C\n", temperature);
    }

    /* Чтение давления */
    if (ioctl(fd, SPI_CMD_READ_PRESS, &pressure) < 0) {
        perror("ioctl (read pressure)");
    } else {
        float mm_rt_st = pressure/133.3;
        printf("Pressure: %.2f Pa\n", pressure);
        printf("Pressure: %.2f mm.rt.st\n", mm_rt_st);
    }

    /* Чтение высоты */
    if (ioctl(fd, SPI_CMD_READ_ALT, &altitude) < 0) {
        perror("ioctl (read altitude)");
    } else {
        printf("Altitude: %.2f m\n", altitude);
    }

    /* Проведение калибровки */
    if (ioctl(fd, SPI_CMD_CALIBRATE, 0) < 0) {
        perror("ioctl (calibrate)");
    } else {
        printf("Calibration performed.\n");
    }

    /* Чтение калибровочных коэффициентов */
    if (ioctl(fd, SPI_CMD_READ_CALIB, &calib) < 0) {
        perror("ioctl (read calibration)");
    } else {
        printf("Calibration Coefficients:\n");
        printf("AC1: %d\n", calib.AC1);
        printf("AC2: %d\n", calib.AC2);
        printf("AC3: %d\n", calib.AC3);
        printf("AC4: %u\n", calib.AC4);
        printf("AC5: %u\n", calib.AC5);
        printf("AC6: %u\n", calib.AC6);
        printf("B1: %d\n", calib.B1);
        printf("B2: %d\n", calib.B2);
        printf("MB: %d\n", calib.MB);
        printf("MC: %d\n", calib.MC);
        printf("MD: %d\n", calib.MD);
    }

    /* Получение информации о студенте */
    if (ioctl(fd, SPI_CMD_READ_STUDENT, student_info) < 0) {
        perror("ioctl (read student info)");
    } else {
        printf("Student Info: %s\n", student_info);
    }

    close(fd);
    return EXIT_SUCCESS;
}
