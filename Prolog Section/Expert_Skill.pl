skill(john, java).
skill(john, python).
skill(anna, design).

job(developer).
job(designer).

requires(developer, java).
requires(developer, python).
requires(designer, design).

suitable(Person, Job) :-
    skill(Person, Skill),
    requires(Job, Skill).