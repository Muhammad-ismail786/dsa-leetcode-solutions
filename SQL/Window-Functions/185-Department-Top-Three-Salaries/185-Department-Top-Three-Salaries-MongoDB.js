// 185. Department Top Three Salaries
// MongoDB

db.Employee.aggregate([
    {
        $setWindowFields: {
            partitionBy: "$departmentId",
            sortBy: { salary: -1 },
            output: {
                salary_rank: {
                    $denseRank: {}
                }
            }
        }
    },
    {
        $match: {
            salary_rank: { $lte: 3 }
        }
    },
    {
        $lookup: {
            from: "Department",
            localField: "departmentId",
            foreignField: "id",
            as: "department"
        }
    },
    {
        $unwind: "$department"
    },
    {
        $project: {
            _id: 0,
            Department: "$department.name",
            Employee: "$name",
            Salary: "$salary"
        }
    }
]);
