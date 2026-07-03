import numpy as np
from numba import njit, float64, int64, int32
from optframe.components import XSolution, XProblem, XConstructive, XMinimize
from optframe.engine import Engine

class SubstitutionSolution(object):
    def __init__(self):
        self.n : int = 0
        self.lookup : np.ndarray = np.array([], dtype=np.int32)
    
    def __deepcopy__(self, memo):
        new_sol = SubstitutionSolution()
        new_sol.n = self.n
        new_sol.lookup = self.lookup.copy()
        return new_sol

    def __str__(self):
        return f"SubstitutionSolution(n={self.n}; lookup={self.lookup})"



class SubstitutionProblem(object):
    def __init__(self):
        self.engine = Engine()
        self.n : int = 0

    @staticmethod
    def generateSolution(problem: 'SubstitutionProblem') -> SubstitutionSolution:
        sol = SubstitutionSolution()
        sol.n = problem.n
        sol.lookup = np.arange(problem.n, dtype=np.int32)
        np.random.shuffle(sol.lookup)
        return sol

    @njit(float64(int32[:], int64, int64, float64, float64, float64), fastmath=True)
    def _compute_score_jit(
        lookup: np.ndarray, N: int, n_bits: int,
        fixed_point_penalty: float = 1.0,
        non_linearity_penalty: float = 1.0,
        sac_penalty: float = 1.0
    ) -> float:
        score = 0.0

        for i in range(N):
            if (lookup[i] == i or lookup[i] == (1<<n_bits)-1 - i):
                score += fixed_point_penalty
        
        # Non-Linearity
        for i in range(N):
            for j in range(i + 1, N):
                if lookup[i] ^ lookup[j] == lookup[i ^ j]:
                    score += non_linearity_penalty

        # Strict Avalanche Criterion (SAC)
        flip_counts = np.zeros((n_bits, n_bits), dtype=np.int32)
        for i in range(N):
            for j in range(n_bits):
                first = lookup[i]
                second = lookup[i ^ (1 << j)]
                diff = first ^ second
                
                # Bitwise check unrolled by the compiler
                for k in range(n_bits):
                    if (diff >> k) & 1:
                        flip_counts[j, k] += 1
                        
        ideal_flips = N / 2.0
        for j in range(n_bits):
            for k in range(n_bits):
                # Numba handles the absolute value inline efficiently
                score += sac_penalty * abs(ideal_flips - flip_counts[j, k])

        return score

    @staticmethod
    def minimize(problem: 'SubstitutionProblem', sol: SubstitutionSolution) -> float:
        N = problem.n
        n_bits = int(np.log2(N))
        return SubstitutionProblem._compute_score_jit(
            sol.lookup, N, n_bits, 1.0, 1.0, 1.0
        )
        
    def __str__(self):
        return f"SubstitutionProblem(n={self.n})"

assert isinstance(SubstitutionSolution, XSolution)     # composition tests 
assert isinstance(SubstitutionProblem,  XProblem)      # composition tests 
assert isinstance(SubstitutionProblem,  XConstructive) # composition tests    
assert isinstance(SubstitutionProblem,  XMinimize)     # composition tests


from optframe.components import Move, XNS

class MoveSwap(Move):
    def __init__(self, _i :int, _j :int):
        self.i = _i
        self.j = _j
    
    def apply(self, problem: SubstitutionProblem, sol: SubstitutionSolution) -> 'MoveSwap':
        sol.lookup[self.i], sol.lookup[self.j] = sol.lookup[self.j], sol.lookup[self.i]
        return MoveSwap(self.i, self.j)

    def canBeApplied(self, problem: SubstitutionProblem, sol: SubstitutionSolution) -> bool:
        return True

    def eq(self, problem: SubstitutionProblem, m2: 'MoveSwap') -> bool:
        return self.i == m2.i and self.j == m2.j

class NSMoveSwap(object):
    @staticmethod
    def randomMove(problem: SubstitutionProblem, sol: SubstitutionSolution) -> MoveSwap:
        import random
        return MoveSwap(random.randint(0, problem.n-1), random.randint(0, problem.n-1))
    
assert isinstance(NSMoveSwap, XNS)



# -------------------------------------------------


problem = SubstitutionProblem()
problem.n = 256

problem.engine.setup(problem)
ev_idx = 0
c_idx = 0
is_idx = 0
problem.engine.add_ns_class(problem, NSMoveSwap) 
ns_idx = 0


from optframe.heuristics import BasicSimulatedAnnealing, BRKGA
# pack NS into a NS list
list_idx = problem.engine.create_component_list("[ OptFrame:NS 0 ]", "OptFrame:NS[]")


sa = BasicSimulatedAnnealing(problem.engine, 0, 0, list_idx, 0.995, 1000, 99999)


print("will invoke Simulated Annealing")
sout = sa.search(10000.0)
print("Best solution: ",   sout.best_s)
print("Best evaluation: ", sout.best_e)
