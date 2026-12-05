program openmp_host_assoc_08
implicit none
integer :: i, n, r(4)
n = 10
!$omp parallel do
do i = 1, 4
    block
        integer :: n
        n = -100
        call set(i)
    end block
end do
!$omp end parallel do
print *, r
if (any(r /= [11, 12, 13, 14])) error stop
contains
subroutine set(k)
    integer, intent(in) :: k
    r(k) = n + k
end subroutine
end program
