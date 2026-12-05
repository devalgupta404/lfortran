program openmp_127
implicit none
integer :: v, w
call set(v)
call add(v, w)
print *, v, w
if (v /= 1 .or. w /= 2) error stop
contains
subroutine set(v)
    integer, intent(out) :: v
    !$omp barrier
    v = 1
end subroutine
subroutine add(v, w)
    integer, intent(in) :: v
    integer, intent(out) :: w
    !$omp taskwait
    w = v + 1
end subroutine
end program
