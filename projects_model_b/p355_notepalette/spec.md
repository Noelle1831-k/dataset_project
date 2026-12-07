# NotePalette CLI

Line protocol; whitespace-separated `KEY=value` options. Commands:
`CREATE id name category layout`, `ADD id hex role note`, `UPDATE id idx field value`,
`REMOVE id idx`, `REORDER id from to`, `ROLLBACK id steps`,
`REPORT mode=detail id`, `REPORT mode=filter category sort limit`,
`REPORT mode=rank metric limit`. Blank lines and `#` comments are ignored.
Selections are 1-based. Errors print `ERR <CODE>` and keep exit status 0.
