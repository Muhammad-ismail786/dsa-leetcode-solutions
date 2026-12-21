

# 185. Department Top Three Salaries

## Intuition

The goal is to find employees who earn one of the top three **unique salaries** within their respective departments.

We can use the `DENSE_RANK()` window function to assign rankings based on employee salaries.

Employees with the same salary receive the same rank, ensuring that duplicate salaries do not affect the ranking.

## Approach

1. Use a subquery to retrieve employee names, salaries, and department IDs from the `Employee` table.
2. Apply `DENSE_RANK()` to rank salaries within each department.
3. Use `PARTITION BY departmentId` to calculate rankings independently for each department.
4. Use `ORDER BY salary DESC` to rank salaries from highest to lowest.
5. Join the ranked employees with the `Department` table to retrieve department names.
6. Filter the results using `WHERE salary_rank <= 3` to return employees whose salaries fall within the top three unique salaries.

## Complexity

- **Time complexity:** Approximately $$O(n \log n)$$ due to sorting salaries within departments.
- **Space complexity:** Approximately $$O(n)$$ for ranking and intermediate results.

Where `n` represents the number of employees.

## Code

```mysql
SELECT
    d.name AS Department,
    e.name AS Employee,
    e.salary AS Salary
FROM (
    SELECT
        name,
        salary,
        departmentId,
        DENSE_RANK() OVER (
            PARTITION BY departmentId
            ORDER BY salary DESC
        ) AS salary_rank
    FROM Employee
) AS e
JOIN Department AS d
    ON e.departmentId = d.id
WHERE e.salary_rank <= 3;
```

