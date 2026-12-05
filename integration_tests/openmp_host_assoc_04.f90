program openmp_host_assoc_04
implicit none
integer :: i, base, r(8)
base = 100
!$omp parallel do
do i = 1, 8
    call set(i)
end do
!$omp end parallel do
print *, r
do i = 1, 8
    if (r(i) /= base + i) error stop
end do
contains
subroutine set(k)
    integer, intent(in) :: k
    r(k) = base + k
end subroutine
end program
