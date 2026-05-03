bird(sparrow).
bird(penguin).
bird(eagle).

can_fly(sparrow).
can_fly(eagle).

cannot_fly(penguin).

flies(X) :- bird(X), can_fly(X).