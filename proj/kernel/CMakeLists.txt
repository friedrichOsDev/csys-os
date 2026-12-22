set(KERNEL_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(INCLUDE_DIR "${KERNEL_DIR}/include")
set(LINKER_SCRIPT "${KERNEL_DIR}/src/arch/x86_64/linker.ld")

file(GLOB_RECURSE KERNEL_SOURCES CONFIGURE_DEPENDS
    "${KERNEL_DIR}/src/*.c"
    "${KERNEL_DIR}/src/*.asm"
    "${KERNEL_DIR}/src/*.s"
)

file(GLOB_RECURSE MATH_SOURCES CONFIGURE_DEPENDS
    "${KERNEL_DIR}/src/lib/math/*.c"
)

add_executable(kernel.elf ${KERNEL_SOURCES})

target_include_directories(kernel.elf PRIVATE "${INCLUDE_DIR}")

target_compile_options(kernel.elf PRIVATE
    $<$<COMPILE_LANGUAGE:C>:
        -ffreestanding -m64 -mcmodel=kernel -mno-red-zone -mno-mmx
        -fno-stack-protector -fno-builtin -fno-strict-aliasing
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -fwrapv -fno-common -fno-pic -fno-pie -fcf-protection=none
        -fno-asynchronous-unwind-tables
    >
    $<$<AND:$<COMPILE_LANGUAGE:C>,$<CONFIG:Debug>>:-O0 -g -DKERNEL_DEBUG_BUILD>
    $<$<AND:$<COMPILE_LANGUAGE:C>,$<CONFIG:Release>>:-O2>
)

csys_set_project_warnings(kernel.elf)
if(MATH_SOURCES)
    csys_relax_math_warnings("${MATH_SOURCES}")
endif()

# GCC Static Analysis (-DCSYS_ENABLE_ANALYZER=ON)
if(CSYS_ENABLE_ANALYZER)
    target_compile_options(kernel.elf PRIVATE
        $<$<COMPILE_LANGUAGE:C>:-fanalyzer -fanalyzer-checker=taint>
    )
endif()

# Precompiled Header
# target_precompile_headers(kernel.elf PRIVATE "${INCLUDE_DIR}/pch.h")

# Linker-Flags
target_link_options(kernel.elf PRIVATE
    -nostdlib
    -Wl,-m,elf_x86_64
    -Wl,-T,${LINKER_SCRIPT}
    -Wl,-z,noexecstack
)
set_target_properties(kernel.elf PROPERTIES LINK_DEPENDS "${LINKER_SCRIPT}")

set(ISO_DIR "${CMAKE_BINARY_DIR}/iso")
set(ISO_IMAGE "${CMAKE_BINARY_DIR}/csys-os.iso")
set(GRUB_CFG "${KERNEL_DIR}/grub/grub.cfg")
set(OVMF_CODE "${KERNEL_DIR}/uefi/OVMF_CODE.4m.fd")
set(OVMF_VARS "${KERNEL_DIR}/uefi/my_OVMF_VARS.4m.fd")

add_custom_command(
    OUTPUT "${ISO_IMAGE}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${ISO_DIR}/boot/grub"
    COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:kernel.elf>" "${ISO_DIR}/boot/kernel.elf"
    COMMAND ${CMAKE_COMMAND} -E copy "${GRUB_CFG}" "${ISO_DIR}/boot/grub/grub.cfg"
    COMMAND grub-mkrescue -o "${ISO_IMAGE}" "${ISO_DIR}"
    DEPENDS kernel.elf "${GRUB_CFG}"
    COMMENT "Creating bootable ISO: ${ISO_IMAGE}"
)

add_custom_target(iso DEPENDS "${ISO_IMAGE}")

add_custom_target(run
    COMMAND qemu-system-x86_64
        -machine q35
        -drive if=pflash,format=raw,readonly=on,file=${OVMF_CODE}
        -drive if=pflash,format=raw,file=${OVMF_VARS}
        -smp 4
        -m 8G
        -vga virtio
        -cdrom "${ISO_IMAGE}"
        -d int,cpu_reset
        -D "${CMAKE_BINARY_DIR}/qemu.log"
        -serial "file:${CMAKE_BINARY_DIR}/serial.log"
    DEPENDS iso
    USES_TERMINAL
)