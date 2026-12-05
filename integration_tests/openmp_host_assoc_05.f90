program openmp_host_assoc_05
implicit none
integer :: i, n, r(8)
n = 8
!$omp parallel do
do i = 1, n
    call set(i)
end do
!$omp end parallel do
print *, r
do i = 1, 8
    if (r(i) /= n + i) error stop
end do
contains
subroutine set(k)
    integer, intent(in) :: k
    r(k) = n + k
end subroutine
end program
