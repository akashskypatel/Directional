# Floating-point contraction policy for Directional project targets.
#
# A fused multiply-add rounds once where separate multiply and add round twice,
# so a compiler that contracts changes the rounding of a sum or a sign test. The
# defaults differ: GCC uses -ffp-contract=fast in GNU modes, Clang and AppleClang
# use -ffp-contract=on (which fuses within one expression), and MSVC under
# /fp:precise does not contract in Visual Studio 2022 and later. Each project
# target therefore states the policy itself, so a result does not depend on the
# compiler or the platform default.
#
# MSVC: /fp:precise keeps contraction off; /fp:fast enables it, and /fp:contract
# is an explicit opt-in (https://learn.microsoft.com/cpp/build/reference/fp-specify-floating-point-behavior).

# Sets out_var to the contraction flags for the compiler in use.
function(directional_fp_contraction_flags out_var)
  if(MSVC)
    set(_directional_fp_flags /fp:precise)
  elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    set(_directional_fp_flags -ffp-contract=off)
  else()
    message(
      FATAL_ERROR
        "No floating-point contraction policy for ${CMAKE_CXX_COMPILER_ID}. Add one in cmake/DirectionalFloatingPoint.cmake.")
  endif()
  set(${out_var} ${_directional_fp_flags} PARENT_SCOPE)
endfunction()

# Applies the contraction policy to one project target. Call it beside
# directional_enable_warnings for each project target.
function(directional_enable_fp_contraction_policy target_name)
  directional_fp_contraction_flags(_directional_fp_flags)
  target_compile_options(${target_name} PRIVATE ${_directional_fp_flags})
endfunction()
