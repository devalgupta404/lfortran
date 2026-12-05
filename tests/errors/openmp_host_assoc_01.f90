program openmp_host_assoc_01
implicit none
integer :: n, r(4)
n = 10
call run()
contains
subroutine set(k)
    integer, intent(in) :: k
    r(k) = n + k
end subroutine
subroutine run()
    integer :: i, n
    n = 4
    !$omp parallel do
    do i = 1, n
        call set(i)
    end do
    !$omp end parallel do
end subroutine
end program
