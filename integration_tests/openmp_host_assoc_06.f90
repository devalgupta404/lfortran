program openmp_host_assoc_06
implicit none
integer :: i, r(8)
!$omp parallel do
do i = 1, 8
    r(i) = i
end do
!$omp end parallel do
call check()
contains
subroutine check()
    print *, r
    if (sum(r) /= 36) error stop
end subroutine
end program
