program openmp_128
implicit none
integer :: i, k, bad
bad = 0
!$omp parallel private(i, k) reduction(+:bad)
k = 0
do i = 1, 3
    !$omp barrier
    k = k + 1
end do
if (k /= 3) bad = bad + 1
!$omp end parallel
print *, bad
if (bad /= 0) error stop
end program
