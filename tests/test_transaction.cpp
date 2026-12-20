
#include <gtest/gtest.h>
#include <cstring>

extern "C" {
#include "transaction.h"
#include "inventory.h"
#include "lab.h"
}

class TransactionTest : public ::testing::Test {
protected:
    AppData_t data{};

    void SetUp() override {
        Lab_t lab1{};
        strcpy(lab1.lab_id, "LAB01");
        strcpy(lab1.lab_name, "Electronics Lab");
        strcpy(lab1.building, "Building A");
        ASSERT_EQ(addLab(&data, &lab1), STATUS_SUCCESS);

        Lab_t lab2{};
        strcpy(lab2.lab_id, "LAB02");
        strcpy(lab2.lab_name, "Digital Lab");
        strcpy(lab2.building, "Building B");
        ASSERT_EQ(addLab(&data, &lab2), STATUS_SUCCESS);

        Component_t c1 = createComponent("RES001", "LAB01", 100);
        Component_t c2 = createComponent("RES001", "LAB02", 200);

        ASSERT_EQ(addComponent(&data, &c1), STATUS_SUCCESS);
        ASSERT_EQ(addComponent(&data, &c2), STATUS_SUCCESS);
    }

    Component_t createComponent(
        const char* id,
        const char* lab,
        int quantity
    ) {
        Component_t component{};

        strcpy(component.component_id, id);
        strcpy(component.lab_id, lab);
        strcpy(component.name, "Resistor");
        strcpy(component.category, "Passive");
        strcpy(component.specification, "1K Ohm");

        component.quantity = quantity;
        component.minimum_stock = 10;

        return component;
    }

    Status_t issue(
        const char* transaction_id = "ISS001",
        const char* component_id = "RES001",
        const char* lab_id = "LAB01",
        const char* person = "Student A",
        int quantity = 20,
        const char* date = "2026-12-20"
    ) {
        return issueComponent(
            &data, transaction_id, component_id,
            lab_id, person, quantity, date
        );
    }

    Status_t returnStock(
        const char* transaction_id = "RET001",
        const char* component_id = "RES001",
        const char* lab_id = "LAB01",
        const char* person = "Student A",
        int quantity = 10,
        const char* date = "2026-12-20"
    ) {
        return returnComponent(
            &data, transaction_id, component_id,
            lab_id, person, quantity, date
        );
    }

    int stock(const char* lab_id = "LAB01") {
        return findComponent(&data, "RES001", lab_id)->quantity;
    }
};

// 1. Successful issue
TEST_F(TransactionTest, IssueComponentSuccessfully) {
    EXPECT_EQ(issue(), STATUS_SUCCESS);
    EXPECT_EQ(stock(), 80);
    EXPECT_EQ(data.transaction_count, 1);
}

// 2. Successful return
TEST_F(TransactionTest, ReturnComponentSuccessfully) {
    ASSERT_EQ(issue(), STATUS_SUCCESS);

    EXPECT_EQ(returnStock(), STATUS_SUCCESS);
    EXPECT_EQ(stock(), 90);
    EXPECT_EQ(data.transaction_count, 2);
}

// 3. Verify issue transaction type
TEST_F(TransactionTest, IssueTransactionHasCorrectType) {
    ASSERT_EQ(issue(), STATUS_SUCCESS);

    Transaction_t* transaction = findTransactionById(&data, "ISS001");

    ASSERT_NE(transaction, nullptr);
    EXPECT_EQ(transaction->type, TRANSACTION_ISSUE);
}

// 4. Verify return transaction type
TEST_F(TransactionTest, ReturnTransactionHasCorrectType) {
    ASSERT_EQ(issue(), STATUS_SUCCESS);
    ASSERT_EQ(returnStock(), STATUS_SUCCESS);

    Transaction_t* transaction = findTransactionById(&data, "RET001");

    ASSERT_NE(transaction, nullptr);
    EXPECT_EQ(transaction->type, TRANSACTION_RETURN);
}

// 5. Reject issue with null data
TEST_F(TransactionTest, RejectIssueWithNullData) {
    EXPECT_EQ(
        issueComponent(nullptr, "ISS001", "RES001",
                       "LAB01", "Student A", 10, "2026-12-20"),
        STATUS_INVALID_INPUT
    );
}

// 6. Reject issue with invalid transaction ID
TEST_F(TransactionTest, RejectIssueWithInvalidTransactionId) {
    EXPECT_EQ(issue("ISS@001"), STATUS_INVALID_INPUT);
}

// 7. Reject issue with invalid component ID
TEST_F(TransactionTest, RejectIssueWithInvalidComponentId) {
    EXPECT_EQ(issue("ISS001", "RES@001"), STATUS_INVALID_INPUT);
}

// 8. Reject issue with empty person name
TEST_F(TransactionTest, RejectIssueWithEmptyPersonName) {
    EXPECT_EQ(issue("ISS001", "RES001", "LAB01", ""),
              STATUS_INVALID_INPUT);
}

// 9. Reject issue with zero quantity
TEST_F(TransactionTest, RejectIssueWithZeroQuantity) {
    EXPECT_EQ(issue("ISS001", "RES001", "LAB01", "Student A", 0),
              STATUS_INVALID_INPUT);
}

// 10. Reject issue with negative quantity
TEST_F(TransactionTest, RejectIssueWithNegativeQuantity) {
    EXPECT_EQ(issue("ISS001", "RES001", "LAB01", "Student A", -5),
              STATUS_INVALID_INPUT);
}

// 11. Reject issue with invalid date
TEST_F(TransactionTest, RejectIssueWithInvalidDate) {
    EXPECT_EQ(issue("ISS001", "RES001", "LAB01",
                    "Student A", 10, "2026-02-30"),
              STATUS_INVALID_INPUT);
}

// 12. Reject issue for non-existing component
TEST_F(TransactionTest, RejectIssueForMissingComponent) {
    EXPECT_EQ(issue("ISS001", "RES999"), STATUS_NOT_FOUND);
}

// 13. Reject issue when stock is insufficient
TEST_F(TransactionTest, RejectIssueWithInsufficientStock) {
    EXPECT_EQ(issue("ISS001", "RES001", "LAB01",
                    "Student A", 150),
              STATUS_INSUFFICIENT_STOCK);

    EXPECT_EQ(stock(), 100);
    EXPECT_EQ(data.transaction_count, 0);
}

// 14. Reject duplicate transaction ID
TEST_F(TransactionTest, RejectDuplicateTransactionId) {
    ASSERT_EQ(issue(), STATUS_SUCCESS);

    EXPECT_EQ(issue(), STATUS_DUPLICATE);
    EXPECT_EQ(data.transaction_count, 1);
    EXPECT_EQ(stock(), 80);
}

// 15. Find existing transaction
TEST_F(TransactionTest, FindExistingTransaction) {
    ASSERT_EQ(issue(), STATUS_SUCCESS);

    Transaction_t* transaction =
        findTransactionById(&data, "ISS001");

    ASSERT_NE(transaction, nullptr);
    EXPECT_STREQ(transaction->issued_to, "Student A");
}

// 16. Find non-existing transaction
TEST_F(TransactionTest, FindNonExistingTransaction) {
    EXPECT_EQ(findTransactionById(&data, "ISS999"), nullptr);
}

// 17. Outstanding quantity after one issue
TEST_F(TransactionTest, CalculateOutstandingAfterIssue) {
    ASSERT_EQ(issue(), STATUS_SUCCESS);

    EXPECT_EQ(getOutstandingQuantity(&data, "RES001", "LAB01"), 20);
}

// 18. Outstanding quantity after multiple issues
TEST_F(TransactionTest, CalculateOutstandingAfterMultipleIssues) {
    ASSERT_EQ(issue("ISS001", "RES001", "LAB01", "Student A", 50),
              STATUS_SUCCESS);

    ASSERT_EQ(issue("ISS002", "RES001", "LAB01", "Student B", 30),
              STATUS_SUCCESS);

    EXPECT_EQ(getOutstandingQuantity(&data, "RES001", "LAB01"), 80);
}

// 19. Outstanding quantity after return
TEST_F(TransactionTest, CalculateOutstandingAfterReturn) {
    ASSERT_EQ(issue("ISS001", "RES001", "LAB01", "Student A", 50),
              STATUS_SUCCESS);

    ASSERT_EQ(returnStock("RET001", "RES001", "LAB01", "Student A", 20),
              STATUS_SUCCESS);

    EXPECT_EQ(getOutstandingQuantity(&data, "RES001", "LAB01"), 30);
}

// 20. Reject return without previous issue
TEST_F(TransactionTest, RejectReturnWithoutIssue) {
    EXPECT_EQ(returnStock(), STATUS_INVALID_STATE);
    EXPECT_EQ(stock(), 100);
    EXPECT_EQ(data.transaction_count, 0);
}

// 21. Reject return exceeding outstanding quantity
TEST_F(TransactionTest, RejectExcessiveReturn) {
    ASSERT_EQ(issue(), STATUS_SUCCESS);

    EXPECT_EQ(returnStock("RET001", "RES001", "LAB01",
                          "Student A", 30),
              STATUS_INVALID_STATE);

    EXPECT_EQ(stock(), 80);
    EXPECT_EQ(data.transaction_count, 1);
}

// 22. Allow multiple partial returns
TEST_F(TransactionTest, AllowMultiplePartialReturns) {
    ASSERT_EQ(issue("ISS001", "RES001", "LAB01", "Student A", 50),
              STATUS_SUCCESS);

    EXPECT_EQ(returnStock("RET001", "RES001", "LAB01",
                          "Student A", 20),
              STATUS_SUCCESS);

    EXPECT_EQ(returnStock("RET002", "RES001", "LAB01",
                          "Student A", 30),
              STATUS_SUCCESS);

    EXPECT_EQ(getOutstandingQuantity(&data, "RES001", "LAB01"), 0);
    EXPECT_EQ(stock(), 100);
}

// 23. Allow same component ID in different labs
TEST_F(TransactionTest, MaintainIndependentLabTransactions) {
    ASSERT_EQ(issue("ISS001", "RES001", "LAB01",
                    "Student A", 20), STATUS_SUCCESS);

    ASSERT_EQ(issue("ISS002", "RES001", "LAB02",
                    "Student B", 50), STATUS_SUCCESS);

    EXPECT_EQ(getOutstandingQuantity(&data, "RES001", "LAB01"), 20);
    EXPECT_EQ(getOutstandingQuantity(&data, "RES001", "LAB02"), 50);

    EXPECT_EQ(stock("LAB01"), 80);
    EXPECT_EQ(stock("LAB02"), 150);
}

// 24. Reject return with duplicate transaction ID
TEST_F(TransactionTest, RejectDuplicateReturnTransactionId) {
    ASSERT_EQ(issue("ISS001"), STATUS_SUCCESS);

    ASSERT_EQ(returnStock("RET001"), STATUS_SUCCESS);

    EXPECT_EQ(returnStock("RET001"), STATUS_DUPLICATE);
    EXPECT_EQ(data.transaction_count, 2);
}

// 25. Count transactions by component
TEST_F(TransactionTest, CountTransactionsByComponent) {
    ASSERT_EQ(issue("ISS001"), STATUS_SUCCESS);
    ASSERT_EQ(issue("ISS002"), STATUS_SUCCESS);
    ASSERT_EQ(returnStock("RET001"), STATUS_SUCCESS);

    EXPECT_EQ(countTransactionsByComponent(
        &data, "RES001", "LAB01"), 3);
}

// 26. Count transactions for another lab
TEST_F(TransactionTest, CountTransactionsByLab) {
    ASSERT_EQ(issue("ISS001", "RES001", "LAB01",
                    "Student A", 10), STATUS_SUCCESS);

    ASSERT_EQ(issue("ISS002", "RES001", "LAB02",
                    "Student B", 20), STATUS_SUCCESS);

    EXPECT_EQ(countTransactionsByComponent(
        &data, "RES001", "LAB01"), 1);

    EXPECT_EQ(countTransactionsByComponent(
        &data, "RES001", "LAB02"), 1);
}

// 27. Count transactions when none exist
TEST_F(TransactionTest, CountNoTransactions) {
    EXPECT_EQ(countTransactionsByComponent(
        &data, "RES001", "LAB01"), 0);
}

// 28. Reject invalid outstanding quantity query
TEST_F(TransactionTest, RejectInvalidOutstandingQuery) {
    EXPECT_EQ(getOutstandingQuantity(
        &data, "INVALID@ID", "LAB01"), -1);
}

// 29. Reject invalid transaction count query
TEST_F(TransactionTest, RejectInvalidCountQuery) {
    EXPECT_EQ(countTransactionsByComponent(
        &data, "INVALID@ID", "LAB01"), -1);
}

// 30. Roll back stock if transaction capacity is full
TEST_F(TransactionTest, RollbackStockWhenTransactionCapacityFull) {
    data.transaction_count = MAX_TRANSACTIONS;

    EXPECT_EQ(issue(), STATUS_CAPACITY_FULL);
    EXPECT_EQ(stock(), 100);
    EXPECT_EQ(data.transaction_count, MAX_TRANSACTIONS);
}

// 31. Roll back return stock if transaction capacity is full
TEST_F(TransactionTest, RollbackReturnWhenTransactionCapacityFull) {
    ASSERT_EQ(issue(), STATUS_SUCCESS);

    data.transaction_count = MAX_TRANSACTIONS;

    EXPECT_EQ(returnStock(), STATUS_CAPACITY_FULL);
    EXPECT_EQ(stock(), 80);
    EXPECT_EQ(data.transaction_count, MAX_TRANSACTIONS);
}
