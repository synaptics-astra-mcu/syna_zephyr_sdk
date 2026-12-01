cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(syna_dma_app)

target_sources(app PRIVATE src/main.c)
target_sources_ifdef(CONFIG_SPI_ASYNC app PRIVATE src/spi_tests.c)
