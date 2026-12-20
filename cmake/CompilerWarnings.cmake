function(csys_set_project_warnings target_name)
    set(WARN_BASE
        -Wall -Wextra -Wpedantic
    )

    set(WARN_TYPES
        -Wconversion -Wsign-conversion -Warith-conversion
        -Wdouble-promotion -Wfloat-equal -Wpointer-arith
        -Wwrite-strings -Wenum-conversion
    )

    set(WARN_DECL
        -Wshadow -Wmissing-prototypes -Wmissing-declarations
        -Wredundant-decls -Wnested-externs -Wundef -Wunused-macros
        -Wunused-const-variable=2 -Wmissing-include-dirs -Wdate-time
    )

    set(WARN_FLOW
        -Wswitch-enum -Wswitch-default -Wimplicit-fallthrough=5
        -Wlogical-op -Wduplicated-cond -Wduplicated-branches
        -Wjump-misses-init -Wnull-dereference -Wstrict-overflow=2
        -Wtrampolines
    )

    set(WARN_MEM
        -Warray-bounds=2 -Wstringop-overflow=4 -Wstringop-truncation
        -Wvla -Walloca -Walloc-zero -Wstack-usage=4096
        -Wframe-larger-than=4096 -Wattribute-alias=2
    )

    set(WARN_FMT
        -Wformat=2 -Wformat-signedness -Wformat-overflow=2
        -Wformat-truncation=2
    )

    set(CSYS_WARNINGS
        ${WARN_BASE} ${WARN_TYPES} ${WARN_DECL}
        ${WARN_FLOW} ${WARN_MEM} ${WARN_FMT}
        -Wno-gnu-binary-literal
    )

    if(CSYS_WARNINGS_AS_ERRORS)
        list(APPEND CSYS_WARNINGS -Werror)
    endif()

    target_compile_options(${target_name} PRIVATE
        $<$<COMPILE_LANGUAGE:C>:${CSYS_WARNINGS}>
    )
endfunction()

function(csys_relax_math_warnings files)
    set_source_files_properties(${files} PROPERTIES
        COMPILE_OPTIONS
        "-Wno-float-conversion;-Wno-conversion;-Wno-sign-conversion;-Wno-float-equal;-Wno-switch-default;-Wno-double-promotion;-Wno-duplicated-branches;-Wno-implicit-fallthrough"
    )
endfunction()