animal(dog).
animal(cat).
animal(tiger).

has_fur(dog).
has_fur(cat).
has_stripes(tiger).

pet(X) :- animal(X), has_fur(X), X \= tiger.
wild(X) :- animal(X), has_stripes(X).