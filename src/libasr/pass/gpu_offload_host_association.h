#ifndef LIBASR_PASS_GPU_OFFLOAD_HOST_ASSOCIATION_H
#define LIBASR_PASS_GPU_OFFLOAD_HOST_ASSOCIATION_H

#include <libasr/asr.h>

#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace LCompilers {

/*
The procedures a kernel calls are copied into the kernel's scope. The copy of
an internal procedure names the variables of its host -- the procedure the
loop is in -- and those names now resolve to the kernel's own variables: its
arguments, and the named constants it copies. Device code has no host
association, so each such procedure is given what it names of the kernel
instead:

* A named constant becomes a named constant of the procedure.
* A variable becomes a dummy argument of the procedure, which every call
  hands the variable, as the caller names it. A procedure that calls one
  that is handed a variable is handed it too, to pass it on, and so is the
  variable a shape of such a dummy names.

The same holds one level down: a procedure the kernel calls is copied along
with the procedures it contains, which are given what they name of the copy.
Nothing in device code then reaches into an enclosing procedure, so the
shared pass for nested procedures leaves it alone.
*/
void gpu_lift_host_association(Allocator &al, ASR::Function_t &kernel);

// What a procedure is given in place of the variables of its host (see
// gpu_lift_host_association).
struct LiftedProcedure {
    // The variables of the kernel the procedure is handed, in the order of
    // the dummies they become.
    std::vector<ASR::symbol_t*> passed;
    // A variable of the kernel to the procedure's own symbol for it.
    std::map<ASR::symbol_t*, ASR::symbol_t*> own;
};

/*
Gives `fn`, a procedure that cannot refer to the variables of its host, what it
names of them, `variables`, as gpu_lift_host_association describes, and points
its names of them at its own symbols. Calls of `fn` are not changed.
*/
LiftedProcedure lift_host_variables(Allocator &al, ASR::Function_t &fn,
    const std::set<ASR::symbol_t*> &variables);

// The symbol `caller`, which is not lifted, has for `variable`, or nullptr.
using LiftedActual = std::function<ASR::symbol_t*(ASR::Function_t *caller,
    ASR::symbol_t *variable, const Location &loc)>;

/*
Hands every call in `unit` of a procedure of `lifted` the variables it is
passed: a caller in `lifted` hands its own symbols for them, another caller
what `actual` returns. A call for which `actual` returns nullptr is left alone.
*/
void extend_lifted_calls(Allocator &al, ASR::TranslationUnit_t &unit,
    const std::map<ASR::Function_t*, LiftedProcedure> &lifted,
    const LiftedActual &actual);

/*
The type of a dummy argument in a procedure signature, which must not name the
symbols of a scope: a bound of an array that is not a compile-time constant is
left out. A constant bound is kept, so a "FixedSizeArray" keeps the constant
dimensions its physical type requires.
*/
ASR::ttype_t* gpu_signature_type(Allocator &al, ASR::ttype_t *type);

/*
A procedure device code calls with a routine as an actual argument for a
dummy procedure is cloned for that routine, and the call calls the clone,
which calls the routine directly: device code has no procedure pointers.
Every procedure in the scope of `kernel` is a copy the kernel owns, so the
procedures with a dummy procedure, which only such calls and each other
name, are removed.

Returns the name of a dummy procedure a call does not hand a routine the
clone can call -- a procedure pointer, a dummy procedure of the host, an
absent optional one -- or the empty string when there is none.
*/
std::string gpu_specialize_dummy_procedures(Allocator &al,
    ASR::Function_t &kernel);

} // namespace LCompilers

#endif // LIBASR_PASS_GPU_OFFLOAD_HOST_ASSOCIATION_H
