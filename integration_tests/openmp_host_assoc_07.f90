program openmp_host_assoc_07
implicit none
integer :: i, n, r(4)
n = 10
!$omp parallel do
do i = 1, 4
    call outer(i)
end do
!$omp end parallel do
print *, r
if (any(r /= [11, 12, 13, 14])) error stop
contains
subroutine set(k)
    integer, intent(in) :: k
    r(k) = n + k
end subroutine
subroutine outer(k)
    integer, intent(in) :: k
    integer :: n
    n = -100
    call set(k)
end subroutine
end program
