oid display_catalog(struct Service services[], int service_count) {
  int i;

  printf("\n==================================================================="
         "==============\n");
  printf("                    UNIMAS PRINT CENTRE - SERVICE CATALOG\n");
  printf("====================================================================="
         "============\n");

  if (service_count <= 0) {
    printf("No services available.\n");
    return;
  }

  printf("%-6s %-25s %-11s %-13s %-25s\n", "Code", "Service Name", "Price(RM)",
         "Unit", "Description");
  printf("---------------------------------------------------------------------"
         "------------\n");

  for (i = 0; i < service_count; i++) {
    printf("%-6s %-25.25s RM %-8.2f %-13.13s %-25.25s\n", (services + i)->code,
           (services + i)->name, (services + i)->price, (services + i)->unit,
           (services + i)->description);
  }

  printf("====================================================================="
         "============\n");
  printf(
      "* Student Discount: 10%% | Optional Finishing Fee: RM 2.00 per order\n");
}